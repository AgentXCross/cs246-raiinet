export module graphicaldisplay;

import types;
import gamedisplay;
import subject;
import xwindow;


export class GraphicsDisplay : public GameDisplay {
protected:
    Subject *game;
    Xwindow window;
    PlayerID viewer;
    void drawBoard();
    void drawLink(int x, int y, char symbol, bool visible, LinkType type);
    void drawPlayerInfo(PlayerID who);
public:
    explicit GraphicsDisplay(Subject *game, PlayerID viewer = PlayerID::P1);
    void notify() override;
};
