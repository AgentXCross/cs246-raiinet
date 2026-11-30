#include <cassert>

import types;
import link;

namespace {

void test_constructor_initializes_properties() {
    const Position position{2, 5};
    const Link link{'c', LinkType::DATA, 3, position};

    assert(link.get_id() == 'c');
    assert(link.get_type() == LinkType::DATA);
    assert(link.get_strength() == 3);
    assert(link.get_position() == position);
}

void test_new_link_is_unrevealed() {
    const Link link{'a', LinkType::VIRUS, 1, Position{0, 0}};

    assert(!link.is_revealed());
}

void test_reveal_changes_revealed_state() {
    Link link{'a', LinkType::DATA, 1, Position{0, 0}};

    assert(!link.is_revealed());
    link.reveal();
    assert(link.is_revealed());
}

void test_move_and_set_type_update_properties() {
    Link link{'d', LinkType::DATA, 4, Position{1, 3}};
    const Position destination{2, 3};

    link.move_to(destination);
    assert(link.get_position() == destination);
    assert(link.get_type() == LinkType::DATA);

    link.set_type(LinkType::VIRUS);
    assert(link.get_type() == LinkType::VIRUS);
    assert(link.get_position() == destination);
    assert(link.get_strength() == 4);
    assert(link.get_id() == 'd');
}

} // namespace

int main() {
    test_constructor_initializes_properties();
    test_new_link_is_unrevealed();
    test_reveal_changes_revealed_state();
    test_move_and_set_type_update_properties();
}
