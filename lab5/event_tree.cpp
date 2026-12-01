#include "event_tree.h"
#include <utility>

struct EventTree::Node {
    std::shared_ptr<Event> event;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(std::shared_ptr<Event> e) : event(std::move(e)) {
    }
};

EventTree::EventTree() : root_(nullptr), size_(0) {
}

EventTree::EventTree(EventTree&& other) noexcept : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

EventTree& EventTree::operator=(EventTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

EventTree::~EventTree() = default;

bool EventTree::insert(const Event& event) {
    if (insertNode(root_, event)) {
        size_++;
        return true;
    }
    return false;
}

bool EventTree::remove(const Event& key) {
    if (removeNode(root_, key)) {
        size_--;
        return true;
    }
    return false;
}

std::weak_ptr<Event> EventTree::find(const Event& key) const {
    const Node* node = root_.get();
    while (node != nullptr) {
        if (key < *node->event) {
            node = node->left.get();
        } else if (*node->event < key) {
            node = node->right.get();
        } else {
            return node->event;
        }
    }
    return std::weak_ptr<Event>();
}

std::size_t EventTree::size() const {
    return size_;
}

bool EventTree::empty() const {
    return size_ == 0;
}

std::size_t EventTree::height() const {
    return heightOf(root_.get());
}

Selection EventTree::select(const EventCriterion& criterion) const {
    Selection result;
    collect(root_.get(), criterion, result);
    return result;
}

Selection EventTree::inOrder() const {
    Selection result;
    collectInOrder(root_.get(), result);
    return result;
}

Selection EventTree::reverseOrder() const {
    Selection result;
    collectReverse(root_.get(), result);
    return result;
}

bool EventTree::insertNode(std::unique_ptr<Node>& node, const Event& event) {
    if (!node) {
        node = std::make_unique<Node>(std::make_shared<Event>(event));
        return true;
    }
    if (event < *node->event) {
        return insertNode(node->left, event);
    }
    if (*node->event < event) {
        return insertNode(node->right, event);
    }
    return false;
}

bool EventTree::removeNode(std::unique_ptr<Node>& node, const Event& key) {
    if (!node) {
        return false;
    }
    if (key < *node->event) {
        return removeNode(node->left, key);
    }
    if (*node->event < key) {
        return removeNode(node->right, key);
    }
    if (!node->left) {
        node = std::move(node->right);
    } else if (!node->right) {
        node = std::move(node->left);
    } else {
        node->event = takeMin(node->right);
    }
    return true;
}

std::shared_ptr<Event> EventTree::takeMin(std::unique_ptr<Node>& node) {
    if (node->left) {
        return takeMin(node->left);
    }
    std::shared_ptr<Event> event = std::move(node->event);
    node = std::move(node->right);
    return event;
}

std::size_t EventTree::heightOf(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    std::size_t left = heightOf(node->left.get());
    std::size_t right = heightOf(node->right.get());
    return 1 + (left > right ? left : right);
}

void EventTree::collect(const Node* node, const EventCriterion& criterion, Selection& out) {
    if (node == nullptr) {
        return;
    }
    collect(node->left.get(), criterion, out);
    if (criterion.matches(*node->event)) {
        out.add(node->event);
    }
    collect(node->right.get(), criterion, out);
}

void EventTree::collectInOrder(const Node* node, Selection& out) {
    if (node == nullptr) {
        return;
    }
    collectInOrder(node->left.get(), out);
    out.add(node->event);
    collectInOrder(node->right.get(), out);
}

void EventTree::collectReverse(const Node* node, Selection& out) {
    if (node == nullptr) {
        return;
    }
    collectReverse(node->right.get(), out);
    out.add(node->event);
    collectReverse(node->left.get(), out);
}
