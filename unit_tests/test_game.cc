#include <cassert>

import <iostream>;
import <string>;
import <vector>;
import game;
import link;
import types;

namespace {

using enum Direction;
using enum LinkType;
using enum PlayerID;

const std::vector<LinkSetup> setup{
    {DATA, 1}, {DATA, 2}, {DATA, 3}, {DATA, 4},
    {VIRUS, 1}, {VIRUS, 2}, {VIRUS, 3}, {VIRUS, 4}
};

Game make_game(const std::string &cards = "LFDSP") {
    return Game{setup, setup, cards, "LFDSP"};
}

void test_successful_moves_switch_turns() {
    auto game{make_game()};
    assert(game.get_current_player() == P1);
    assert(game.move('a', SOUTH));
    assert(game.get_current_player() == P2);
    assert(game.move('A', NORTH));
    assert(game.get_current_player() == P1);
}

void test_invalid_moves_keep_turn() {
    auto game{make_game()};
    const Link *original{game.get_link_at(0, 0)};
    assert(!game.move('a', NORTH));
    assert(!game.move('a', EAST));
    assert(!game.move('A', NORTH));
    assert(!game.move('?', SOUTH));
    assert(game.get_current_player() == P1);
    assert(game.get_link_at(0, 0) == original);
    assert(game.get_link_at(1, 0) == nullptr);
}

void test_one_ability_per_turn() {
    auto game{make_game()};
    assert(game.use_ability(4, 'A'));
    assert(game.get_current_player() == P1);
    assert(game.is_ability_used_this_turn());
    assert(!game.use_ability(5, 'B'));
    assert(!game.is_ability_used(P1, 5));
    assert(!game.move('a', NORTH));
    assert(game.is_ability_used_this_turn());
    assert(game.move('a', SOUTH));
    assert(game.get_current_player() == P2 && !game.is_ability_used_this_turn());
}

void test_duplicate_cards_are_independent() {
    auto game{make_game("DDPSL")};
    assert(game.use_ability(1, 'A'));
    assert(game.is_ability_used(P1, 1) && !game.is_ability_used(P1, 2));
    assert(game.move('a', SOUTH) && game.move('H', NORTH));
    assert(!game.use_ability(1, 'B'));
    assert(game.use_ability(2, 'B'));
    assert(game.is_ability_used(P1, 2));
    assert(game.num_abilities_left(P1) == 3);
    assert(game.get_downloaded_data(P1) == 2);
}

const Link *expect_decorated(Game &game, int card) {
    const Link *original{game.get_link_at(0, 0)};
    assert(original != nullptr);
    assert(!game.use_ability(card, '?'));
    assert(game.get_link_at(0, 0) == original);
    assert(!game.is_ability_used(P1, card));
    assert(game.use_ability(card, 'a'));
    const Link *decorated{game.get_link_at(0, 0)};
    assert(decorated != nullptr && decorated != original);
    assert(game.get_player_links(P1).front() == decorated);
    assert(decorated->get_id() == 'a');
    return decorated;
}

bool expect_wrong_owner_rejected(const std::string &cards, int card, char target,
                                 const char *ability_name) {
    auto game{make_game(cards)};
    if (game.use_ability(card, target)) {
        std::cerr << "Wrong-owner target accepted by " << ability_name << '\n';
        return false;
    }
    assert(!game.is_ability_used(P1, card));
    assert(!game.is_ability_used_this_turn());
    return true;
}

bool test_ability_effects_and_invalid_targets() {
    auto boost{make_game()};
    const Link *boosted{expect_decorated(boost, 1)};
    assert(boosted->movement_distance() == 2);
    assert(boost.move('a', SOUTH));
    assert(boost.get_link_at(2, 0) == boosted && boost.get_link_at(0, 0) == nullptr);

    auto firewall{make_game()};
    assert(!firewall.use_ability(2, 'a'));
    assert(!firewall.use_ability(2, Position{8, 2}));
    assert(!firewall.use_ability(2, Position{0, 3}));
    assert(!firewall.use_ability(2, Position{0, 0}));
    assert(firewall.use_ability(2, Position{2, 0}));
    PlayerID owner{P2};
    assert(firewall.firewall_at(2, 0, owner) && owner == P1);

    auto download{make_game("DDPSL")};
    assert(!download.use_ability(1, 'Z'));
    assert(download.use_ability(1, 'A'));
    assert(download.get_link_at(7, 0) == nullptr);
    assert(download.get_downloaded_data(P1) == 1);
    assert(download.move('a', SOUTH) && download.move('H', NORTH));
    assert(!download.use_ability(2, 'A'));
    assert(download.get_downloaded_data(P1) == 1);

    auto scan{make_game()};
    const Link *scanned{scan.get_link_at(7, 0)};
    assert(!scanned->is_revealed());
    assert(!scan.use_ability(4, Position{7, 0}));
    assert(scan.use_ability(4, 'A'));
    assert(scanned->is_revealed() && scanned->get_type() == DATA);
    assert(scanned->get_strength() == 1);

    auto polarize{make_game("PPFDS")};
    const Link *polarized{polarize.get_link_at(0, 0)};
    assert(!polarize.use_ability(1, '?'));
    assert(polarize.use_ability(1, 'a'));
    assert(polarized->get_type() == VIRUS && polarized->get_strength() == 1);
    assert(polarize.move('a', SOUTH) && polarize.move('A', NORTH));
    assert(polarize.use_ability(2, 'a'));
    assert(polarized->get_type() == DATA && polarized->get_strength() == 1);

    auto shield{make_game("HIRDS")};
    assert(expect_decorated(shield, 1)->is_shielded());

    auto disguise{make_game("HIRDS")};
    const Link *disguised{expect_decorated(disguise, 2)};
    assert(disguised->get_type() == DATA && !disguised->is_revealed());
    assert(disguise.move('a', SOUTH));
    assert(disguise.use_ability(4, 'a'));
    assert(disguised->is_revealed());
    assert(disguised->get_type() == DATA && disguised->get_visible_type() == VIRUS);

    auto strengthen{make_game("HIRDS")};
    assert(expect_decorated(strengthen, 3)->get_strength() == 2);

    // The controller checks ownership for text commands. Test the game API directly too.
    const bool boost_rejected{expect_wrong_owner_rejected("LFDSP", 1, 'A', "LinkBoost")};
    const bool download_rejected{expect_wrong_owner_rejected("LFDSP", 3, 'a', "Download")};
    const bool scan_rejected{expect_wrong_owner_rejected("LFDSP", 4, 'a', "Scan")};
    const bool shield_rejected{expect_wrong_owner_rejected("HIRDS", 1, 'A', "Shield")};
    const bool disguise_rejected{expect_wrong_owner_rejected("HIRDS", 2, 'A', "Disguise")};
    const bool strengthen_rejected{expect_wrong_owner_rejected("HIRDS", 3, 'A', "Strengthen")};
    return boost_rejected && download_rejected && scan_rejected &&
        shield_rejected && disguise_rejected && strengthen_rejected;
}

void expect_game_over(char first_target, char second_target, char first_attacker,
                      char first_defender, char second_attacker, char second_defender,
                      char filler, PlayerID expected_winner) {
    auto game{make_game("DDPSL")};
    assert(!game.is_game_over());
    assert(game.use_ability(1, first_target));
    assert(game.move(first_attacker, SOUTH) && game.move(first_defender, NORTH));
    assert(game.use_ability(2, second_target));
    for (int i{0}; i < 2; ++i) {
        assert(game.move(first_attacker, SOUTH) && game.move(first_defender, NORTH));
    }
    assert(game.move(first_attacker, SOUTH));
    assert(!game.is_game_over());
    assert(game.move(filler, expected_winner == P1 ? EAST : WEST));
    for (int i{0}; i < 3; ++i) {
        assert(game.move(second_attacker, SOUTH) && game.move(second_defender, NORTH));
    }
    const bool data_win{expected_winner == P1};
    assert(game.get_downloaded_data(P1) == (data_win ? 3 : 0));
    assert(game.get_downloaded_viruses(P1) == (data_win ? 0 : 3));
    assert(!game.is_game_over());
    assert(game.move(second_attacker, SOUTH));
    assert(game.get_downloaded_data(P1) == (data_win ? 4 : 0));
    assert(game.get_downloaded_viruses(P1) == (data_win ? 0 : 4));
    assert(game.is_game_over() && game.winner() == expected_winner);
    assert(!game.move(second_attacker, SOUTH));
    assert(!game.use_ability(3, second_attacker));
}

void test_download_counts_and_winner() {
    expect_game_over('C', 'D', 'a', 'A', 'b', 'B', 'E', P1);
    expect_game_over('E', 'F', 'g', 'G', 'h', 'H', 'D', P2);
}

} // namespace

int main() {
    test_successful_moves_switch_turns();
    test_invalid_moves_keep_turn();
    test_one_ability_per_turn();
    test_duplicate_cards_are_independent();
    const bool ability_tests_passed{test_ability_effects_and_invalid_targets()};
    test_download_counts_and_winner();
    return ability_tests_passed ? 0 : 1;
}
