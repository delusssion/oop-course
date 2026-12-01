#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include "criteria.h"
#include "electronic_copy.h"
#include "library_commands.h"
#include "library_data.h"
#include "library_queries.h"
#include "printed_copy.h"
#include "registries.h"

class LibraryTest : public ::testing::Test {
protected:
    LibraryData data;
    LibraryCommands commands{data};
    LibraryQueries queries{data};

    void SetUp() override {
        commands.addBranch(Branch{1, "Центральный", "ул. Ленина, 1"});
        commands.addBranch(Branch{2, "Северный", "пр. Мира, 15"});
        commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{1, "Война и мир", "Толстой", 1869, 1}, 1225));
        commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{2, "Анна Каренина", "Толстой", 1878, 2}, 864));
        commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{3, "Мастер и Маргарита", "Булгаков", 1967, 1}, 480));
        commands.addCopy(std::make_unique<ElectronicCopy>(BookInfo{4, "Чистый код", "Мартин", 2008, 2}, "PDF", 2));
    }
};

class ByYearAfter : public CopyCriterion {
public:
    explicit ByYearAfter(int year) : year_(year) {}
    bool matches(const BookCopy& copy) const override { return copy.year() > year_; }

private:
    int year_;
};

class AudioCopy : public BookCopy {
public:
    explicit AudioCopy(const BookInfo& info) : BookCopy(info) {}
    std::string kindName() const override { return "аудио"; }
    int maxLoanDays() const override { return 7; }
    int maxActiveLoans() const override { return 10; }
    std::string details() const override { return "mp3"; }
};

TEST(CopyKinds, PrintedBehaviour) {
    PrintedCopy copy(BookInfo{1, "Книга", "Автор", 2000, 1}, 300);
    EXPECT_EQ(copy.kindName(), "печатная");
    EXPECT_EQ(copy.maxLoanDays(), 14);
    EXPECT_EQ(copy.maxActiveLoans(), 1);
    EXPECT_EQ(copy.details(), "страниц: 300");
}

TEST(CopyKinds, ElectronicBehaviour) {
    ElectronicCopy copy(BookInfo{1, "Книга", "Автор", 2000, 1}, "EPUB", 4);
    EXPECT_EQ(copy.kindName(), "электронная");
    EXPECT_EQ(copy.maxLoanDays(), 30);
    EXPECT_EQ(copy.maxActiveLoans(), 4);
    EXPECT_EQ(copy.details(), "формат: EPUB, лицензий: 4");
}

TEST(CopyKinds, InvalidValuesThrow) {
    EXPECT_THROW(PrintedCopy(BookInfo{1, "Книга", "Автор", 2000, 1}, 0), std::invalid_argument);
    EXPECT_THROW(ElectronicCopy(BookInfo{1, "Книга", "Автор", 2000, 1}, "PDF", 0), std::invalid_argument);
    EXPECT_THROW(PrintedCopy(BookInfo{1, "", "Автор", 2000, 1}, 10), std::invalid_argument);
}

TEST(CopyKinds, RegistryCreatesRightKind) {
    CopyKindRegistry kinds;
    kinds.add("Печатная", "Число страниц", PrintedCopy::read);
    kinds.add("Электронная", "Формат и лицензии", ElectronicCopy::read);
    ASSERT_EQ(kinds.kinds().size(), 2u);

    std::istringstream pages("250");
    std::unique_ptr<BookCopy> printed = kinds.kinds()[0].create(BookInfo{9, "Книга", "Автор", 2020, 1}, pages);
    ASSERT_NE(dynamic_cast<PrintedCopy*>(printed.get()), nullptr);
    EXPECT_EQ(dynamic_cast<PrintedCopy*>(printed.get())->pages(), 250);

    std::istringstream extra("PDF 3");
    std::unique_ptr<BookCopy> electronic = kinds.kinds()[1].create(BookInfo{10, "Книга", "Автор", 2020, 1}, extra);
    ASSERT_NE(dynamic_cast<ElectronicCopy*>(electronic.get()), nullptr);
    EXPECT_EQ(electronic->maxActiveLoans(), 3);

    std::istringstream bad("много");
    EXPECT_THROW(kinds.kinds()[0].create(BookInfo{11, "Книга", "Автор", 2020, 1}, bad), std::invalid_argument);
}

TEST_F(LibraryTest, AddAndFind) {
    EXPECT_EQ(queries.allCopies().size(), 4u);
    const BookCopy* copy = queries.findCopy(3);
    ASSERT_NE(copy, nullptr);
    EXPECT_EQ(copy->title(), "Мастер и Маргарита");
    EXPECT_EQ(queries.findCopy(100), nullptr);
    ASSERT_NE(queries.findBranch(2), nullptr);
    EXPECT_EQ(queries.findBranch(2)->name, "Северный");
}

TEST_F(LibraryTest, AddRejectsDuplicateAndUnknownBranch) {
    EXPECT_THROW(commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{1, "Дубль", "Автор", 2000, 1}, 10)),
                 std::invalid_argument);
    EXPECT_THROW(commands.addCopy(std::make_unique<PrintedCopy>(BookInfo{5, "Книга", "Автор", 2000, 9}, 10)),
                 std::invalid_argument);
    EXPECT_THROW(commands.addBranch(Branch{1, "Ещё один", "адрес"}), std::invalid_argument);
    EXPECT_EQ(queries.allCopies().size(), 4u);
}

TEST_F(LibraryTest, UpdateCopy) {
    commands.updateCopy(BookInfo{3, "Собачье сердце", "Булгаков", 1925, 2});
    const BookCopy* copy = queries.findCopy(3);
    EXPECT_EQ(copy->title(), "Собачье сердце");
    EXPECT_EQ(copy->year(), 1925);
    EXPECT_EQ(copy->branchId(), 2);
    EXPECT_THROW(commands.updateCopy(BookInfo{42, "Нет", "Нет", 2000, 1}), std::invalid_argument);
    EXPECT_THROW(commands.updateCopy(BookInfo{3, "Книга", "Автор", 2000, 7}), std::invalid_argument);
}

TEST_F(LibraryTest, RemoveCopyAlsoRemovesItsLoans) {
    commands.lend(1, "Иванов", 10);
    commands.lend(4, "Петров", 20);
    commands.removeCopy(1);
    EXPECT_EQ(queries.findCopy(1), nullptr);
    ASSERT_EQ(queries.allLoans().size(), 1u);
    EXPECT_EQ(queries.allLoans()[0].copyId, 4);
    EXPECT_THROW(commands.removeCopy(1), std::invalid_argument);
}

TEST_F(LibraryTest, LendDependsOnKind) {
    commands.lend(1, "Иванов", 14);
    EXPECT_THROW(commands.lend(1, "Петров", 5), std::invalid_argument);
    commands.lend(4, "Петров", 30);
    commands.lend(4, "Сидоров", 1);
    EXPECT_THROW(commands.lend(4, "Кузнецов", 3), std::invalid_argument);
    EXPECT_EQ(queries.activeLoans(4), 2u);
    EXPECT_THROW(commands.lend(2, "Иванов", 15), std::invalid_argument);
    EXPECT_THROW(commands.lend(2, "Иванов", 0), std::invalid_argument);
    EXPECT_THROW(commands.lend(99, "Иванов", 3), std::invalid_argument);
}

TEST_F(LibraryTest, ReturnLoan) {
    commands.lend(1, "Иванов", 7);
    int loanId = queries.allLoans()[0].id;
    commands.returnLoan(loanId);
    EXPECT_TRUE(queries.allLoans().empty());
    EXPECT_THROW(commands.returnLoan(loanId), std::invalid_argument);
    commands.lend(1, "Петров", 7);
    EXPECT_EQ(queries.activeLoans(1), 1u);
}

TEST_F(LibraryTest, SelectByBranch) {
    std::vector<const BookCopy*> found = queries.select(ByBranch(1));
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0]->id(), 1);
    EXPECT_EQ(found[1]->id(), 3);
    EXPECT_TRUE(queries.select(ByBranch(5)).empty());
}

TEST_F(LibraryTest, SelectByAuthor) {
    std::vector<const BookCopy*> found = queries.select(ByAuthor("Толстой"));
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0]->title(), "Война и мир");
    EXPECT_EQ(found[1]->title(), "Анна Каренина");
    EXPECT_TRUE(queries.select(ByAuthor("Пушкин")).empty());
}

TEST_F(LibraryTest, CountByCriterion) {
    EXPECT_EQ(queries.count(ByAuthor("Толстой")), 2u);
    EXPECT_EQ(queries.count(ByBranch(2)), 2u);
    EXPECT_EQ(queries.count(ByAuthor("Пушкин")), 0u);
}

TEST_F(LibraryTest, SumAndAverageOfLoanDays) {
    EXPECT_EQ(queries.totalLoanDays(), 0);
    EXPECT_DOUBLE_EQ(queries.averageLoanDays(), 0.0);
    commands.lend(1, "Иванов", 10);
    commands.lend(4, "Петров", 25);
    commands.lend(3, "Сидоров", 4);
    EXPECT_EQ(queries.totalLoanDays(), 39);
    EXPECT_DOUBLE_EQ(queries.averageLoanDays(), 13.0);
}

TEST_F(LibraryTest, TopNewest) {
    std::vector<const BookCopy*> top = queries.topNewest(2);
    ASSERT_EQ(top.size(), 2u);
    EXPECT_EQ(top[0]->year(), 2008);
    EXPECT_EQ(top[1]->year(), 1967);
    EXPECT_EQ(queries.topNewest(10).size(), 4u);
    EXPECT_TRUE(queries.topNewest(0).empty());
}

TEST_F(LibraryTest, RemoveWhere) {
    commands.lend(1, "Иванов", 10);
    EXPECT_EQ(commands.removeWhere(ByAuthor("Толстой")), 2u);
    EXPECT_EQ(queries.allCopies().size(), 2u);
    EXPECT_TRUE(queries.allLoans().empty());
    EXPECT_EQ(commands.removeWhere(ByAuthor("Толстой")), 0u);
}

TEST_F(LibraryTest, CriterionRegistryCreatesCriteria) {
    CriterionRegistry criteria;
    criteria.add("По филиалу", "Номер филиала", ByBranch::fromText);
    criteria.add("По автору", "Автор", ByAuthor::fromText);
    ASSERT_EQ(criteria.kinds().size(), 2u);
    std::unique_ptr<CopyCriterion> byBranch = criteria.kinds()[0].create("2");
    EXPECT_EQ(queries.count(*byBranch), 2u);
    std::unique_ptr<CopyCriterion> byAuthor = criteria.kinds()[1].create("Булгаков");
    EXPECT_EQ(queries.count(*byAuthor), 1u);
    EXPECT_THROW(criteria.kinds()[0].create("abc"), std::invalid_argument);
}

TEST_F(LibraryTest, NewCriterionWithoutChangingServices) {
    CriterionRegistry criteria;
    criteria.add("Новее года", "Год",
                 [](const std::string& text) { return std::make_unique<ByYearAfter>(std::stoi(text)); });
    std::unique_ptr<CopyCriterion> criterion = criteria.kinds()[0].create("1870");
    EXPECT_EQ(queries.count(*criterion), 3u);
    EXPECT_EQ(commands.removeWhere(*criterion), 3u);
    EXPECT_EQ(queries.allCopies().size(), 1u);
}

TEST_F(LibraryTest, NewKindWithoutChangingServices) {
    commands.addCopy(std::make_unique<AudioCopy>(BookInfo{7, "Аудиокнига", "Толстой", 2020, 1}));
    EXPECT_EQ(queries.count(ByAuthor("Толстой")), 3u);
    commands.lend(7, "Иванов", 7);
    EXPECT_THROW(commands.lend(7, "Петров", 8), std::invalid_argument);
    EXPECT_EQ(queries.topNewest(1)[0]->kindName(), "аудио");
}
