module textdisplay;

import <vector>;

import link;
import types;

TextDisplay::TextDisplay(Subject *game, std::ostream &out):
    game{game},
    out{out}
{
    game->attach(this);
    notify();
}

void TextDisplay::print_player(PlayerID player) const {
    PlayerID curr_player{game->get_current_player()};

    out << "Player " << (player == PlayerID::P1 ? 1 : 2) << ":\n";
    out << "Downloaded: " << game->get_downloaded_data(player)
        << "D, " << game->get_downloaded_viruses(player) << "V\n";
    out << "Abilities: " << game->num_abilities_left(player) << "\n";

    const std::vector<const Link *> links{game->get_player_links(player)};
    int halfway_idx{3};
    int num_links{8};

    for (int i{0}; i < num_links; ++i) {
        const Link *link{links[i]};
        bool own_link{is_own_link(curr_player, link->get_id())};

        out << link->get_id() << ": ";

        if (own_link || link->is_revealed()) {
            LinkType display_type{
                own_link ? link->get_type() : link->get_visible_type()
            };

            out << (display_type == LinkType::DATA ? 'D' : 'V')
                << link->get_strength() << " ";
        } else {
            out << "?  ";
        }

        if (i == halfway_idx) {
            out << "\n";
        }
    }

    out << "\n";
}

void TextDisplay::print_board() const {
    int chars_per_row{8};
    int total_board_tiles{64};

    out << "========\n";
    for (int row{0}; row < chars_per_row; ++row) {
        for (int col{0}; col < chars_per_row; ++col) {
            const Link *link{game->get_link_at(row, col)};
            PlayerID firewall_owner{PlayerID::P1};

            if (link != nullptr) {
                out << link->get_id();
            } else if (game->is_server_port(row, col)) {
                out << 'S';
            } else if (game->firewall_at(row, col, firewall_owner)) {
                if (firewall_owner == PlayerID::P1) {
                    out << 'm';
                } else {
                    out << 'w';
                }
            } else {
                out << '.';
            }
        }

        out << "\n";
    }

    out << "========\n";
}

void TextDisplay::notify() {
    print_player(PlayerID::P1);
    print_board();
    print_player(PlayerID::P2);
}
