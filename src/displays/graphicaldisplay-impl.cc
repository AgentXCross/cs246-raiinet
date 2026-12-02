module graphicaldisplay;

import <memory>;
import <string>;
import <vector>;

import link;

GraphicsDisplay::GraphicsDisplay(Subject *game):
    game{game},
    window{window_width, window_height},
    viewer{PlayerID::P2},
    show_active_player_info{true}
{
    game->attach(this);
    notify();
}

GraphicsDisplay::GraphicsDisplay(Subject *game, PlayerID viewer):
    game{game},
    window{window_width, window_height},
    viewer{viewer},
    show_active_player_info{false}
{
    game->attach(this);
    notify();
}

void GraphicsDisplay::notify() {
    draw_board(); // already overrides the graphical display

    window.fillRectangle(
        info_x - 5, 50,
        window_width - info_x + 5,
        window_height - 50,
        Xwindow::White
    );

    draw_player_info(PlayerID::P1);
    draw_player_info(PlayerID::P2);
}

void GraphicsDisplay::draw_board() {
    window.fillRectangle(
        board_x - cell_padding,
        board_y - cell_padding,
        8 * cell_size + 2 * cell_padding,
        8 * cell_size + 2 * cell_padding,
        Xwindow::Black
    );
    window.drawString(board_x, 32, "RAIInet");

    // information_viewer is who is viewing the board
    const PlayerID information_viewer{
        show_active_player_info ? game->get_current_player() : viewer
    };

    const int links_per_row{8};
    for (int row{0}; row < links_per_row; ++row) {
        for (int col{0}; col < links_per_row; ++col) {
            // Player 2 is the default viewpoint
            const int screen_row{
                viewer == PlayerID::P2 ? row : 7 - row
            };
            const int screen_col{
                viewer == PlayerID::P2 ? col : 7 - col
            };

            const int x{board_x + screen_col * cell_size};
            const int y{board_y + screen_row * cell_size};
            const Link *link{game->get_link_at(row, col)};

            if (link != nullptr) {
                const bool own_link{is_own_link(information_viewer, link->get_id())};
                bool visible{own_link || link->is_revealed()};
                const LinkType type{
                    own_link ? link->get_type() : link->get_visible_type()
                };

                draw_link(x, y, link->get_id(), visible, type);
            } else if (game->is_server_port(row, col)) {
                window.fillRectangle(
                    x, y, cell_size - cell_padding, cell_size - cell_padding,
                    Xwindow::Green
                );
                window.drawString(x + 16, y + 28, "S");
            } else {
                PlayerID firewall_owner{};
                if (game->firewall_at(row, col, firewall_owner)) {
                    const bool owned_by_p1{firewall_owner == PlayerID::P1};
                    window.fillRectangle(
                        x, y, cell_size - cell_padding, cell_size - cell_padding,
                        owned_by_p1 ? Xwindow::Orange : Xwindow::Magenta
                    );
                    window.drawString(x + 16, y + 28, owned_by_p1 ? "m" : "w");
                } else {
                    window.fillRectangle(
                        x, y, cell_size - cell_padding, cell_size - cell_padding,
                        Xwindow::White
                    );
                }
            }
        }
    }
}

void GraphicsDisplay::draw_link(
    int x, int y, char symbol, bool visible, LinkType type
) {
    const int colour{!visible
        ? Xwindow::Green
        : (type == LinkType::DATA ? Xwindow::Blue : Xwindow::Red)};
    window.fillRectangle(
        x, y, cell_size - cell_padding, cell_size - cell_padding, colour
    );
    window.drawString(x + 16, y + 28, std::string(1, symbol));
}

void GraphicsDisplay::draw_player_info(PlayerID who) {
    const int player_number{who == PlayerID::P1 ? 1 : 2};
    const int y{78 + (player_number - 1) * 226};
    const std::string heading{"Player " + std::to_string(player_number) + ":"};
    const std::string downloaded{
        "Downloaded: " + std::to_string(game->get_downloaded_data(who)) +
        "D, " + std::to_string(game->get_downloaded_viruses(who)) + "V"
    };
    const std::string abilities{
        "Abilities: " + std::to_string(game->num_abilities_left(who))
    };

    window.drawString(info_x, y, heading);
    window.drawString(info_x, y + 22, downloaded);
    window.drawString(info_x, y + 44, abilities);

    const PlayerID information_viewer{
        show_active_player_info ? game->get_current_player() : viewer
    };

    const std::vector<const Link *> links{game->get_player_links(who)};
    for (int i{0}; i < links.size(); ++i) {
        const Link *link{links[i]};
        const bool own_link{is_own_link(information_viewer, link->get_id())};
        const int col{i / 4};
        const int row{i % 4};
        const int x{info_x + col * 145};
        const int link_y{y + 76 + row * 22};
        std::string label{1, link->get_id()};
        label += ": ";

        if (own_link || link->is_revealed()) {
            const LinkType type{
                own_link ? link->get_type() : link->get_visible_type()
            };
            label += type == LinkType::DATA ? 'D' : 'V';
            label += std::to_string(link->get_strength());
        } else {
            label += '?';
        }

        window.drawString(x, link_y, label);
    }
}
