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
    bool follows_current_player;

    void drawBoard();
    void drawLink(int x, int y, char symbol, bool visible, LinkType type);
    void drawPlayerInfo(PlayerID who);

  public:
    explicit GraphicsDisplay(Subject *game);
    GraphicsDisplay(Subject *game, PlayerID viewer);

    // The caller owns both displays and must keep them alive with the game.
    static std::vector<std::unique_ptr<GraphicsDisplay>>
    create_player_displays(Subject *game);

    void notify() override;
};
