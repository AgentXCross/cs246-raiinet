export module graphicaldisplay;

import <memory>;
import <vector>;

import types;
import gamedisplay;
import subject;
import xwindow;


export class GraphicsDisplay : public GameDisplay {
protected:
    const int window_width{675};
    const int window_height{500};
    const int board_x{20};
    const int board_y{58};
    const int cell_size{48};
    const int cell_padding{2};
    const int info_x{420};

    Subject *game;
    Xwindow window;
    PlayerID viewer;
    bool show_active_player_info; 
    // With the dual display, the viewer players information is always shown
    // With the single display, the information must adjust

    void draw_board();
    void draw_link(int x, int y, char symbol, bool visible, LinkType type);
    void draw_player_info(PlayerID who);

public:
    explicit GraphicsDisplay(Subject *game);
    explicit GraphicsDisplay(Subject *game, PlayerID viewer);
    // the viewer is the player on the bottom, default PlayerID::P2

    void notify() override;
};
