module textdisplay;

import <vector>;

import link;
impor types;

TextDisplay::TextDisplay(Subject *game, std::ostream &out):
    game{game},
    out{out},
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
        if (links[i]->is_revealed() || is_own_link(curr_player, links[i]->get_id())) {
            out << links[i]->get_id() << ": " 
                << links[i]->get_type_as_char() << links[i]->get_strength() << " ";
        } else {
            out << links[i]->get_id() << ": " 
                << " ? ";
        }

        if (i == halfway_idx) {
            out << "\n";
        }
    }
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
            } else if (is_server_port(row, col)) {
                out << 'S';
            } else if (firewall_at(row, col, firewall_owner)) {
                if (firewall_owner == PlayerID::P1) {
                    out << 'm';
                } else {
                    out << 'n';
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
