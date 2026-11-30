#include <cassert>

import <string>;
import <vector>;
import ability;
import link;
import player;
import types;

namespace {

using enum LinkType;
using enum PlayerID;

const std::vector<LinkSetup> setup{
    {DATA, 1}, {DATA, 2}, {DATA, 3}, {DATA, 4},
    {VIRUS, 1}, {VIRUS, 2}, {VIRUS, 3}, {VIRUS, 4}
};

void expect_starting_links(PlayerID id, char first, int back_row, int front_row) {
    Player player{id, setup, "LFDSP"};
    const auto links{player.get_links()};
    assert(links.size() == 8);
    for (int col{0}; col < 8; ++col) {
        const char expected_id{static_cast<char>(first + col)};
        const Position expected_position{col == 3 || col == 4 ? front_row : back_row, col};
        assert(links[col]->get_id() == expected_id);
        assert(links[col]->get_position() == expected_position);
        assert(player.get_link(expected_id) == links[col]);
    }
}

void test_starting_links() {
    expect_starting_links(P1, 'a', 0, 1);
    expect_starting_links(P2, 'A', 7, 6);
}

void test_invalid_link_ids() {
    Player top{P1, setup, "LFDSP"};
    Player bottom{P2, setup, "LFDSP"};
    assert(top.get_link('i') == nullptr);
    assert(top.get_link('A') == nullptr);
    assert(bottom.get_link('@') == nullptr);
    assert(bottom.get_link('a') == nullptr);
}

void test_ability_ids() {
    Player player{P1, setup, "LFDSP"};
    const Player &const_player{player};
    const char *names[]{"LinkBoost", "Firewall", "Download", "Scan", "Polarize"};
    for (int id{1}; id <= 5; ++id) {
        const Ability *ability{player.get_ability(id)};
        assert(ability != nullptr && ability == const_player.get_ability(id));
        assert(ability->get_name() == names[id - 1]);
    }
    assert(player.get_ability(0) == nullptr && player.get_ability(6) == nullptr);
    assert(const_player.get_ability(0) == nullptr && const_player.get_ability(6) == nullptr);
}

void test_download_counters() {
    Player player{P1, setup, "LFDSP"};
    assert(player.get_downloaded_data() == 0 && player.get_downloaded_viruses() == 0);
    player.download(player.get_link('a'));
    assert(player.get_downloaded_data() == 1 && player.get_downloaded_viruses() == 0);
    player.download(player.get_link('e'));
    assert(player.get_downloaded_data() == 1 && player.get_downloaded_viruses() == 1);
}

void test_win_and_loss_thresholds() {
    Player winner{P1, setup, "LFDSP"};
    Player loser{P2, setup, "LFDSP"};
    for (int i{0}; i < 4; ++i) {
        assert(!winner.has_won() && !loser.has_lost());
        winner.download(winner.get_link(static_cast<char>('a' + i)));
        loser.download(loser.get_link(static_cast<char>('E' + i)));
    }
    assert(winner.has_won() && !winner.has_lost());
    assert(loser.has_lost() && !loser.has_won());
}

void test_decorator_stacking_and_duplicates() {
    Player player{P1, setup, "LFDSP"};
    using Decorate = Link *(Player::*)(char);
    const Decorate decorators[]{
        &Player::boost_link, &Player::shield_link,
        &Player::disguise_link, &Player::strengthen_link
    };
    for (const Decorate decorate : decorators) {
        const Link *previous{player.get_link('a')};
        const Link *decorated{(player.*decorate)('a')};
        assert(decorated != nullptr && decorated != previous);
        assert((player.*decorate)('a') == nullptr);
        assert(player.get_link('a') == decorated);
    }
    Link *link{player.get_link('a')};
    link->reveal();
    assert(link->movement_distance() == 2 && link->is_shielded());
    assert(link->get_strength() == 2);
    assert(link->get_type() == DATA && link->get_visible_type() == VIRUS);
}

} // namespace

int main() {
    test_starting_links();
    test_invalid_link_ids();
    test_ability_ids();
    test_download_counters();
    test_win_and_loss_thresholds();
    test_decorator_stacking_and_duplicates();
}
