#include "creature_list.hpp"

#include <algorithm>
#include <cstdio>

bool CreatureList::shouldInsertBefore(const Creature &existing, const Creature &incoming) const {
    if (existing.initiative != incoming.initiative) {
        return existing.initiative < incoming.initiative;
    }
    return existing.name > incoming.name;
}

bool CreatureList::add(const std::string &name, int initiative) {
    Creature entry{ name, initiative };

    size_t insert_at = items_.size();
    items_.push_back(entry); // reserve space
    while (insert_at > 0 && shouldInsertBefore(items_[insert_at - 1], entry)) {
        items_[insert_at] = items_[insert_at - 1];
        --insert_at;
    }
    items_[insert_at] = entry;

    if (items_.size() == 1) {
        selected_index_ = 0;
    } else if (insert_at <= selected_index_) {
        ++selected_index_;
    }

    return true;
}

void CreatureList::moveSelection(int delta) {
    if (items_.empty() || delta == 0) return;
    size_t steps = static_cast<size_t>(std::abs(delta)) % items_.size();
    if (steps == 0) return;
    if (delta < 0) {
        selected_index_ = (selected_index_ + items_.size() - steps) % items_.size();
    } else {
        selected_index_ = (selected_index_ + steps) % items_.size();
    }
}

std::vector<std::string> CreatureList::render() const {
    std::vector<std::string> lines;
    lines.emplace_back("Creatures:");
    for (size_t i = 0; i < items_.size(); ++i) {
        const Creature &c = items_[i];
        char buf[256];
        std::snprintf(buf, sizeof(buf), "%s%s (%d)", (i == selected_index_) ? " > " : " - ", c.name.c_str(), c.initiative);
        lines.emplace_back(buf);
    }
    return lines;
}
