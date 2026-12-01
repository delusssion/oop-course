#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <utility>
#include "criterion.h"
#include "event_tree.h"

Event key(int year, int month, int day) {
    return Event(Date{year, month, day});
}

void fill_demo(EventTree& tree) {
    tree.insert(Event("Конференция", Date{2024, 6, 20}));
    tree.insert(Event("Выставка", Date{2023, 11, 5}));
    tree.insert(Event("Олимпиада", Date{2024, 10, 1}));
    tree.insert(Event("Хакатон", Date{2024, 3, 15}));
    tree.insert(Event("Концерт", Date{2025, 2, 10}));
    tree.insert(Event("Фестиваль", Date{2024, 12, 31}));
}

bool is_strictly_increasing(const Selection& s) {
    for (std::size_t i = 1; i < s.size(); i++) {
        std::shared_ptr<Event> prev = s.at(i - 1).lock();
        std::shared_ptr<Event> cur = s.at(i).lock();
        if (!prev || !cur || !(*prev < *cur)) {
            return false;
        }
    }
    return true;
}

TEST(EventTest, KeyOrderAndEquality) {
    Event a("A", Date{2024, 1, 31});
    Event b("B", Date{2024, 2, 1});
    Event c("C", Date{2023, 12, 31});
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(c < a);
    EXPECT_TRUE(a == Event("Другое имя", Date{2024, 1, 31}));
    EXPECT_FALSE(a == b);
}

TEST(EventTest, InvalidDateThrows) {
    EXPECT_THROW(Event("X", Date{2023, 2, 29}), std::invalid_argument);
    EXPECT_THROW(Event("X", Date{2024, 13, 1}), std::invalid_argument);
    EXPECT_NO_THROW(Event("X", Date{2024, 2, 29}));
}

TEST(TreeTest, InsertAndDuplicate) {
    EventTree tree;
    EXPECT_TRUE(tree.empty());
    EXPECT_TRUE(tree.insert(Event("A", Date{2024, 1, 1})));
    EXPECT_TRUE(tree.insert(Event("B", Date{2024, 1, 2})));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_FALSE(tree.insert(Event("C", Date{2024, 1, 1})));
    EXPECT_EQ(tree.size(), 2u);
}

TEST(TreeTest, FindReturnsRealRecord) {
    EventTree tree;
    fill_demo(tree);
    std::shared_ptr<Event> found = tree.find(key(2024, 3, 15)).lock();
    ASSERT_TRUE(found);
    EXPECT_EQ(found->name(), "Хакатон");
}

TEST(TreeTest, FindMissingAndRemovedGiveEmpty) {
    EventTree tree;
    fill_demo(tree);
    EXPECT_TRUE(tree.find(key(2000, 1, 1)).expired());
    EXPECT_TRUE(tree.remove(key(2024, 3, 15)));
    EXPECT_TRUE(tree.find(key(2024, 3, 15)).expired());
}

TEST(TreeTest, Height) {
    EventTree tree;
    EXPECT_EQ(tree.height(), 0u);
    tree.insert(key(2024, 5, 5));
    EXPECT_EQ(tree.height(), 1u);
    tree.insert(key(2024, 3, 3));
    tree.insert(key(2024, 7, 7));
    EXPECT_EQ(tree.height(), 2u);
    tree.insert(key(2024, 1, 1));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, InOrderIncreasingReverseDecreasing) {
    EventTree tree;
    fill_demo(tree);
    Selection forward = tree.inOrder();
    Selection backward = tree.reverseOrder();
    ASSERT_EQ(forward.size(), 6u);
    ASSERT_EQ(backward.size(), 6u);
    EXPECT_TRUE(is_strictly_increasing(forward));
    for (std::size_t i = 0; i < 6; i++) {
        EXPECT_EQ(forward.at(i).lock()->name(), backward.at(5 - i).lock()->name());
    }
    EXPECT_EQ(forward.at(0).lock()->name(), "Выставка");
    EXPECT_EQ(forward.at(5).lock()->name(), "Концерт");
}

TEST(TreeTest, RemoveLeaf) {
    EventTree tree;
    fill_demo(tree);
    EXPECT_TRUE(tree.remove(key(2024, 12, 31)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(is_strictly_increasing(tree.inOrder()));
}

TEST(TreeTest, RemoveNodeWithOneChild) {
    EventTree tree;
    fill_demo(tree);
    EXPECT_TRUE(tree.remove(key(2023, 11, 5)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(is_strictly_increasing(tree.inOrder()));
    EXPECT_FALSE(tree.find(key(2024, 3, 15)).expired());
}

TEST(TreeTest, RemoveNodeWithTwoChildren) {
    EventTree tree;
    fill_demo(tree);
    EXPECT_TRUE(tree.remove(key(2024, 6, 20)));
    EXPECT_EQ(tree.size(), 5u);
    Selection all = tree.inOrder();
    EXPECT_TRUE(is_strictly_increasing(all));
    EXPECT_EQ(all.at(2).lock()->name(), "Олимпиада");
    EXPECT_TRUE(tree.remove(key(2024, 10, 1)));
    EXPECT_TRUE(is_strictly_increasing(tree.inOrder()));
    EXPECT_EQ(tree.size(), 4u);
}

TEST(TreeTest, RemoveMissingKey) {
    EventTree tree;
    fill_demo(tree);
    EXPECT_FALSE(tree.remove(key(1999, 9, 9)));
    EXPECT_EQ(tree.size(), 6u);
    EventTree empty;
    EXPECT_FALSE(empty.remove(key(2024, 1, 1)));
}

TEST(TreeTest, MoveLeavesSourceEmpty) {
    EventTree a;
    fill_demo(a);
    EventTree b(std::move(a));
    EXPECT_EQ(a.size(), 0u);
    EXPECT_EQ(a.height(), 0u);
    EXPECT_EQ(b.size(), 6u);
    EventTree c;
    c = std::move(b);
    EXPECT_EQ(b.size(), 0u);
    EXPECT_EQ(c.size(), 6u);
    EXPECT_TRUE(a.insert(key(2024, 1, 1)));
}

TEST(SelectTest, VariantCriterion) {
    EventTree tree;
    fill_demo(tree);
    DateRangeCriterion criterion(Date{2024, 1, 1}, Date{2025, 1, 1});
    Selection s = tree.select(criterion);
    ASSERT_EQ(s.size(), 4u);
    EXPECT_EQ(s.at(0).lock()->name(), "Хакатон");
    EXPECT_EQ(s.at(1).lock()->name(), "Конференция");
    EXPECT_EQ(s.at(2).lock()->name(), "Олимпиада");
    EXPECT_EQ(s.at(3).lock()->name(), "Фестиваль");
}

TEST(SelectTest, RangeBorders) {
    EventTree tree;
    fill_demo(tree);
    DateRangeCriterion criterion(Date{2024, 3, 15}, Date{2024, 10, 1});
    Selection s = tree.select(criterion);
    ASSERT_EQ(s.size(), 2u);
    EXPECT_EQ(s.at(0).lock()->name(), "Хакатон");
    EXPECT_EQ(s.at(1).lock()->name(), "Конференция");
}

TEST(SelectTest, NoMatchesGivesEmptySelection) {
    EventTree tree;
    fill_demo(tree);
    DateRangeCriterion criterion(Date{1990, 1, 1}, Date{1991, 1, 1});
    EXPECT_TRUE(tree.select(criterion).empty());
    EventTree empty;
    EXPECT_TRUE(empty.select(AllEventsCriterion()).empty());
}

TEST(SelectTest, DifferentCriteriaDifferentResults) {
    EventTree tree;
    fill_demo(tree);
    Selection range = tree.select(DateRangeCriterion(Date{2024, 1, 1}, Date{2025, 1, 1}));
    Selection all = tree.select(AllEventsCriterion());
    Selection year = tree.select(YearCriterion(2025));
    EXPECT_EQ(range.size(), 4u);
    EXPECT_EQ(all.size(), 6u);
    ASSERT_EQ(year.size(), 1u);
    EXPECT_EQ(year.at(0).lock()->name(), "Концерт");
}

TEST(SelectTest, SelectDoesNotChangeTree) {
    EventTree tree;
    fill_demo(tree);
    std::size_t size_before = tree.size();
    std::size_t height_before = tree.height();
    Selection before = tree.inOrder();
    tree.select(DateRangeCriterion(Date{2024, 1, 1}, Date{2025, 1, 1}));
    Selection after = tree.inOrder();
    EXPECT_EQ(tree.size(), size_before);
    EXPECT_EQ(tree.height(), height_before);
    for (std::size_t i = 0; i < before.size(); i++) {
        EXPECT_EQ(before.at(i).lock(), after.at(i).lock());
    }
}

TEST(SelectionTest, CopyIsIndependent) {
    EventTree tree;
    fill_demo(tree);
    Selection a = tree.select(DateRangeCriterion(Date{2024, 1, 1}, Date{2025, 1, 1}));
    Selection b(a);
    b.add(tree.find(key(2025, 2, 10)));
    EXPECT_EQ(a.size(), 4u);
    EXPECT_EQ(b.size(), 5u);
    tree.remove(key(2024, 6, 20));
    EXPECT_EQ(a.expiredCount(), 1u);
    EXPECT_EQ(b.expiredCount(), 1u);
    EXPECT_EQ(a.size(), 4u);
    EXPECT_EQ(b.size(), 5u);
}

TEST(SelectionTest, MoveLeavesSourceEmpty) {
    EventTree tree;
    fill_demo(tree);
    Selection a = tree.inOrder();
    Selection b(std::move(a));
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.capacity(), 0u);
    EXPECT_EQ(b.size(), 6u);
    Selection c;
    c = std::move(b);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(c.size(), 6u);
    EXPECT_EQ(c.at(0).lock()->name(), "Выставка");
}

TEST(SelectionTest, CapacityDoubles) {
    Selection s;
    EXPECT_EQ(s.capacity(), 0u);
    std::shared_ptr<Event> e = std::make_shared<Event>("A", Date{2024, 1, 1});
    s.add(e);
    EXPECT_EQ(s.capacity(), 1u);
    s.add(e);
    EXPECT_EQ(s.capacity(), 2u);
    s.add(e);
    EXPECT_EQ(s.capacity(), 4u);
    EXPECT_THROW(s.at(3), std::out_of_range);
}

TEST(SelectionTest, RemovedRecordExpires) {
    EventTree tree;
    fill_demo(tree);
    Selection s = tree.select(DateRangeCriterion(Date{2024, 1, 1}, Date{2025, 1, 1}));
    EXPECT_EQ(s.expiredCount(), 0u);
    EXPECT_TRUE(tree.remove(key(2024, 3, 15)));
    EXPECT_EQ(s.size(), 4u);
    EXPECT_EQ(s.expiredCount(), 1u);
    EXPECT_EQ(s.at(0).lock(), nullptr);
    EXPECT_EQ(s.at(1).lock()->name(), "Конференция");
}

TEST(CounterTest, TreeReleasesAllRecords) {
    int before = Event::aliveCount();
    {
        EventTree tree;
        fill_demo(tree);
        EXPECT_EQ(Event::aliveCount(), before + 6);
        EXPECT_TRUE(tree.remove(key(2024, 6, 20)));
        EXPECT_EQ(Event::aliveCount(), before + 5);
        EXPECT_FALSE(tree.remove(key(2000, 1, 1)));
        EXPECT_EQ(Event::aliveCount(), before + 5);
    }
    EXPECT_EQ(Event::aliveCount(), before);
}

TEST(CounterTest, SelectionDoesNotKeepRecordsAlive) {
    int before = Event::aliveCount();
    Selection s;
    {
        EventTree tree;
        fill_demo(tree);
        s = tree.inOrder();
    }
    EXPECT_EQ(Event::aliveCount(), before);
    EXPECT_EQ(s.size(), 6u);
    EXPECT_EQ(s.expiredCount(), 6u);
}
