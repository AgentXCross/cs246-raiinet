#include <cassert>

import <memory>;
import board;
import link;
import linkdecorator;
import types;

namespace {

using enum Direction;
using enum LinkType;
using enum PlayerID;

struct MoveResult {
    bool moved;
    Link *downloaded;
    PlayerID downloader;
};

MoveResult move(Board &board, Link &link, Direction direction) {
    Link *downloaded{nullptr};
    PlayerID downloader{P1};
    const bool moved{board.move_link(&link, direction, downloaded, downloader)};
    return {moved, downloaded, downloader};
}

void expect_blocked(Board &board, Link &link, Direction direction) {
    const Position original{link.get_position()};
    const auto result{move(board, link, direction)};
    assert(!result.moved && result.downloaded == nullptr);
    assert(link.get_position() == original);
    assert(board.link_at(original.get_row(), original.get_col()) == &link);
}

void test_ordinary_movement() {
    Board board;
    Link link{'a', DATA, 1, {2, 3}};
    board.place_link(&link, {2, 3});

    const auto result{move(board, link, SOUTH)};
    assert(result.moved && result.downloaded == nullptr);
    assert(board.link_at(2, 3) == nullptr);
    assert(board.link_at(3, 3) == &link);
    assert((link.get_position() == Position{3, 3}));
}

void test_forbidden_edges() {
    Board board;
    Link top{'a', DATA, 1, {0, 0}};
    Link bottom{'A', DATA, 1, {7, 7}};
    board.place_link(&top, {0, 0});
    board.place_link(&bottom, {7, 7});

    expect_blocked(board, top, NORTH);
    expect_blocked(board, top, WEST);
    expect_blocked(board, bottom, SOUTH);
    expect_blocked(board, bottom, EAST);
}

void test_friendly_occupancy() {
    Board board;
    Link mover{'a', DATA, 1, {2, 2}};
    Link friend_link{'b', VIRUS, 2, {2, 3}};
    board.place_link(&mover, {2, 2});
    board.place_link(&friend_link, {2, 3});

    expect_blocked(board, mover, EAST);
    assert(board.link_at(2, 3) == &friend_link);
    assert(!mover.is_revealed() && !friend_link.is_revealed());
}

void test_friendly_port() {
    Board board;
    Link link{'a', DATA, 1, {1, 3}};
    board.place_link(&link, {1, 3});

    expect_blocked(board, link, NORTH);
    assert(board.link_at(0, 3) == nullptr);
}

void test_opponent_port() {
    Board board;
    Link link{'a', DATA, 1, {6, 3}};
    board.place_link(&link, {6, 3});

    const auto result{move(board, link, SOUTH)};
    assert(result.moved && result.downloaded == &link && result.downloader == P2);
    assert(board.link_at(6, 3) == nullptr);
    assert(board.link_at(7, 3) == nullptr);
}

void expect_battle(int attacker_strength, int defender_strength, bool attacker_wins) {
    Board board;
    Link attacker{'a', DATA, attacker_strength, {2, 2}};
    Link defender{'A', VIRUS, defender_strength, {3, 2}};
    board.place_link(&attacker, {2, 2});
    board.place_link(&defender, {3, 2});

    const auto result{move(board, attacker, SOUTH)};
    assert(result.moved);
    assert(result.downloaded == (attacker_wins ? &defender : &attacker));
    assert(result.downloader == (attacker_wins ? P1 : P2));
    assert(attacker.is_revealed() && defender.is_revealed());
    assert(board.link_at(2, 2) == nullptr);
    assert(board.link_at(3, 2) == (attacker_wins ? &attacker : &defender));
}

void test_battles() {
    expect_battle(4, 2, true);
    expect_battle(1, 3, false);
    expect_battle(2, 2, true);
}

void test_firewalls() {
    Board board;
    Link virus{'a', VIRUS, 4, {2, 2}};
    Link data{'b', DATA, 2, {2, 3}};
    Link defender{'A', DATA, 1, {4, 2}};
    board.place_link(&virus, {2, 2});
    board.place_link(&data, {2, 3});
    board.place_link(&defender, {4, 2});

    assert(!board.place_firewall({-1, 2}, P2));
    assert(!board.place_firewall({2, 2}, P2));
    assert(!board.place_firewall({0, 3}, P2));
    assert(board.place_firewall({3, 2}, P2));
    assert(board.place_firewall({3, 3}, P2));
    assert(!board.place_firewall({3, 2}, P1));
    PlayerID owner{P1};
    assert(board.firewall_at(3, 2, owner) && owner == P2);

    const auto own_firewall{move(board, defender, NORTH)};
    assert(own_firewall.moved && own_firewall.downloaded == nullptr);
    assert(!defender.is_revealed());

    const auto virus_result{move(board, virus, SOUTH)};
    assert(virus_result.moved && virus_result.downloaded == &virus);
    assert(virus_result.downloader == P1 && virus.is_revealed());
    assert(board.link_at(2, 2) == nullptr);
    assert(board.link_at(3, 2) == &defender);
    assert(!defender.is_revealed());

    const auto data_result{move(board, data, SOUTH)};
    assert(data_result.moved && data_result.downloaded == nullptr);
    assert(data.is_revealed() && board.link_at(3, 3) == &data);
}

void test_boosts_and_shields() {
    Board board;
    BoostedLink boosted{std::make_unique<Link>('a', DATA, 2, Position{4, 0})};
    Link obstacle{'b', DATA, 2, {5, 0}};
    board.place_link(&boosted, {4, 0});
    board.place_link(&obstacle, {5, 0});

    const auto jump{move(board, boosted, SOUTH)};
    assert(jump.moved && jump.downloaded == nullptr);
    assert(board.link_at(4, 0) == nullptr && board.link_at(6, 0) == &boosted);
    assert(board.link_at(5, 0) == &obstacle);
    const auto exit{move(board, boosted, SOUTH)};
    assert(exit.moved && exit.downloaded == &boosted && exit.downloader == P1);
    assert(board.link_at(6, 0) == nullptr);

    ShieldedLink shielded{std::make_unique<Link>('c', DATA, 1, Position{2, 2})};
    Link stronger{'A', VIRUS, 4, {3, 2}};
    board.place_link(&shielded, {2, 2});
    board.place_link(&stronger, {3, 2});

    const auto blocked_attack{move(board, shielded, SOUTH)};
    assert(blocked_attack.moved && blocked_attack.downloaded == nullptr);
    assert(board.link_at(2, 2) == &shielded && board.link_at(3, 2) == &stronger);
    assert(!shielded.is_shielded());
    const auto second_attack{move(board, shielded, SOUTH)};
    assert(second_attack.moved && second_attack.downloaded == &shielded);
    assert(second_attack.downloader == P2 && board.link_at(2, 2) == nullptr);

    ShieldedLink defender{std::make_unique<Link>('B', DATA, 1, Position{4, 4})};
    Link attacker{'d', DATA, 2, {3, 4}};
    board.place_link(&defender, {4, 4});
    board.place_link(&attacker, {3, 4});
    const auto blocked_capture{move(board, attacker, SOUTH)};
    assert(blocked_capture.moved && blocked_capture.downloaded == nullptr);
    assert(board.link_at(3, 4) == &attacker && board.link_at(4, 4) == &defender);
    assert(!defender.is_shielded());
    const auto capture{move(board, attacker, SOUTH)};
    assert(capture.moved && capture.downloaded == &defender && capture.downloader == P1);
    assert(board.link_at(3, 4) == nullptr && board.link_at(4, 4) == &attacker);
}

} // namespace

int main() {
    test_ordinary_movement();
    test_forbidden_edges();
    test_friendly_occupancy();
    test_friendly_port();
    test_opponent_port();
    test_battles();
    test_firewalls();
    test_boosts_and_shields();
}
