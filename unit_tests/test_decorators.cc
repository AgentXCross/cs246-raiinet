#include <cassert>

import <memory>;
import link;
import linkdecorator;
import types;

namespace {

std::unique_ptr<Link> make_link(int strength = 2) {
    return std::make_unique<Link>('a', LinkType::DATA, strength, Position{1, 2});
}

void test_boost() {
    auto base{make_link()};
    assert(base->movement_distance() == 1);
    const BoostedLink link{std::move(base)};
    assert(link.movement_distance() == 2);
}

void test_strengthen() {
    const StrengthenedLink link{make_link(2)};
    const StrengthenedLink capped{make_link(4)};
    assert(link.get_strength() == 3);
    assert(capped.get_strength() == 4);
}

void test_shield() {
    ShieldedLink link{make_link()};
    assert(link.is_shielded());
    link.consume_shield();
    assert(!link.is_shielded());
}

void test_disguise() {
    DisguisedLink link{make_link()};
    assert(!link.is_revealed());
    assert(link.get_type() == LinkType::DATA);
    assert(link.get_visible_type() == LinkType::DATA);
    link.reveal();
    assert(link.is_revealed());
    assert(link.get_type() == LinkType::DATA);
    assert(link.get_visible_type() == LinkType::VIRUS);
}

void test_stacking() {
    auto boosted{std::make_unique<BoostedLink>(make_link())};
    auto strengthened{std::make_unique<StrengthenedLink>(std::move(boosted))};
    auto shielded{std::make_unique<ShieldedLink>(std::move(strengthened))};
    DisguisedLink link{std::move(shielded)};

    link.reveal();
    assert(link.get_id() == 'a');
    assert(link.get_type() == LinkType::DATA);
    assert(link.get_visible_type() == LinkType::VIRUS);
    assert(link.movement_distance() == 2);
    assert(link.get_strength() == 3);
    assert(link.is_shielded());
    link.consume_shield();
    assert(!link.is_shielded());
    assert(link.movement_distance() == 2 && link.get_strength() == 3);
    assert(link.get_visible_type() == LinkType::VIRUS);
}

void test_mutations_reach_wrapped_link() {
    auto base{make_link()};
    const Link *wrapped{base.get()};
    BoostedLink link{std::move(base)};
    const Position destination{3, 6};

    link.move_to(destination);
    link.set_type(LinkType::VIRUS);
    link.reveal();
    assert(wrapped->get_position() == destination && link.get_position() == destination);
    assert(wrapped->get_type() == LinkType::VIRUS && link.get_type() == LinkType::VIRUS);
    assert(wrapped->is_revealed() && link.is_revealed());
}

} // namespace

int main() {
    test_boost();
    test_strengthen();
    test_shield();
    test_disguise();
    test_stacking();
    test_mutations_reach_wrapped_link();
}
