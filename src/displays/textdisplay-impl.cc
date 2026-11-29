module textdisplay;

import <ostream>;
import <vector>;

import link;

TextDisplay::TextDisplay(Subject *game, std::ostream &out, PlayerID viewer):
    game{game},
    out{out},
    viewer{viewer}
{
    game->attach(this);
    notify();
}

void TextDisplay::notify() {
    out << *this;
}

std::ostream &operator<<(std::ostream &os, const TextDisplay &td) {
    const auto print_player = [&os, &td](PlayerID player) {
        os << "Player " << (player == PlayerID::P1 ? 1 : 2) << ":\n";
        os << "Downloaded: " << td.game->get_downloaded_data(player)
            << "D, " << td.game->get_downloaded_viruses(player) << "V\n";

        int remaining_abilities{0};
        for (int ability_id{1}; ability_id <= abilities_per_player; ++ability_id) {
            if (!td.game->is_ability_used(player, ability_id)) {
                ++remaining_abilities;
            }
        }
        os << "Abilities: " << remaining_abilities << '\n';

        const std::vector<const Link *> links{td.game->get_player_links(player)};
        for (std::size_t i{0}; i < links.size(); ++i) {
            if (i != 0) os << (i % 4 == 0 ? '\n' : ' ');
            const Link *link{links[i]};
            os << link->get_id() << ": ";
            if (!GameDisplay::is_visible(*link, td.viewer)) {
                os << '?';
                continue;
            }

            PlayerID owner{};
            owner_of(link->get_id(), owner);
            const LinkType type{owner == td.viewer
                ? link->get_type()
                : link->get_visible_type()};
            os << (type == LinkType::DATA ? 'D' : 'V') << link->get_strength();
        }
        os << '\n';
    };

    print_player(PlayerID::P1);
    os << "========\n";
    for (int row{0}; row < 8; ++row) {
        for (int col{0}; col < 8; ++col) {
            const Link *link{td.game->get_link_at(row, col)};
            if (link != nullptr) {
                os << link->get_id();
            } else if (td.game->is_server_port(row, col)) {
                os << 'S';
            } else {
                PlayerID firewall_owner{};
                os << (td.game->firewall_at(row, col, firewall_owner) ? '#' : '.');
            }
        }
        os << '\n';
    }
    os << "========\n";
    print_player(PlayerID::P2);
    return os;
}
