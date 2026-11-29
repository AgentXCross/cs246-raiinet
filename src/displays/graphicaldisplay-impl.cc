module graphicaldisplay;

import <string>;

import link;

namespace {
constexpr int window_width{500};
constexpr int window_height{500};
constexpr int board_x{58};
constexpr int board_y{38};
constexpr int cell_size{48};
constexpr int cell_padding{2};
}

GraphicsDisplay::GraphicsDisplay(Subject *game, PlayerID viewer):
    game{game},
    window{window_width, window_height},
    viewer{viewer}
{
    game->attach(this);
    notify();
}

void GraphicsDisplay::notify() {
    drawBoard();
    drawPlayerInfo(PlayerID::P1);
    drawPlayerInfo(PlayerID::P2);
}

void GraphicsDisplay::drawBoard() {
    window.fillRectangle(
        board_x - cell_padding,
        board_y - cell_padding,
        8 * cell_size + 2 * cell_padding,
        8 * cell_size + 2 * cell_padding,
        Xwindow::Black
    );
    window.drawString(board_x, 24, "RAIInet");

    for (int row{0}; row < 8; ++row) {
        for (int col{0}; col < 8; ++col) {
            const int screen_row{viewer == PlayerID::P1 ? row : 7 - row};
            const int screen_col{viewer == PlayerID::P1 ? col : 7 - col};
            const int x{board_x + screen_col * cell_size};
            const int y{board_y + screen_row * cell_size};
            const Link *link{game->get_link_at(row, col)};

            if (link != nullptr) {
                const bool visible{is_visible(*link, viewer)};
                PlayerID owner{};
                owner_of(link->get_id(), owner);
                const LinkType type{owner == viewer
                    ? link->get_type()
                    : link->get_visible_type()};
                drawLink(x, y, link->get_id(), visible, type);
            } else if (game->is_server_port(row, col)) {
                window.fillRectangle(
                    x, y, cell_size - cell_padding, cell_size - cell_padding,
                    Xwindow::Green
                );
                window.drawString(x + 16, y + 28, "S");
            } else {
                PlayerID firewall_owner{};
                if (game->firewall_at(row, col, firewall_owner)) {
                    window.fillRectangle(
                        x, y, cell_size - cell_padding, cell_size - cell_padding,
                        Xwindow::Red
                    );
                    window.drawString(x + 16, y + 28, "#");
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

void GraphicsDisplay::drawLink(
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

void GraphicsDisplay::drawPlayerInfo(PlayerID who) {
    const int player_number{who == PlayerID::P1 ? 1 : 2};
    int remaining_abilities{0};
    for (int ability_id{1}; ability_id <= abilities_per_player; ++ability_id) {
        if (!game->is_ability_used(who, ability_id)) {
            ++remaining_abilities;
        }
    }

    const int y{442 + (player_number - 1) * 22};
    window.drawString(
        board_x,
        y,
        "P" + std::to_string(player_number) + ": " +
            std::to_string(game->get_downloaded_data(who)) + "D " +
            std::to_string(game->get_downloaded_viruses(who)) + "V, abilities " +
            std::to_string(remaining_abilities)
    );
}
