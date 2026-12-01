#pragma once
#include <cstddef>
#include <memory>
#include "criterion.h"
#include "event.h"
#include "selection.h"

class EventTree {
public:
    EventTree();
    EventTree(const EventTree&) = delete;
    EventTree& operator=(const EventTree&) = delete;
    EventTree(EventTree&& other) noexcept;
    EventTree& operator=(EventTree&& other) noexcept;
    ~EventTree();

    bool insert(const Event& event);
    bool remove(const Event& key);
    std::weak_ptr<Event> find(const Event& key) const;

    std::size_t size() const;
    bool empty() const;
    std::size_t height() const;

    Selection select(const EventCriterion& criterion) const;
    Selection inOrder() const;
    Selection reverseOrder() const;

private:
    struct Node;

    static bool insertNode(std::unique_ptr<Node>& node, const Event& event);
    static bool removeNode(std::unique_ptr<Node>& node, const Event& key);
    static std::shared_ptr<Event> takeMin(std::unique_ptr<Node>& node);
    static std::size_t heightOf(const Node* node);
    static void collect(const Node* node, const EventCriterion& criterion, Selection& out);
    static void collectInOrder(const Node* node, Selection& out);
    static void collectReverse(const Node* node, Selection& out);

    std::unique_ptr<Node> root_;
    std::size_t size_;
};
