export module textdisplay;

import <iostream>;

import types;
import gamedisplay;
import subject;


export class TextDisplay : public GameDisplay {
protected:
    Subject *game;
    std::ostream &out;

    void print_player(PlayerID player) const;
    void print_board() const;

public:
    TextDisplay(
        Subject *game,
        std::ostream &out
    );

    // Pull data from the Subject, and print
    void notify() override;
};
