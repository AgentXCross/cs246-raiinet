export module gamedisplay;

import types;
import link;
import board;


// Abstract observer
export class GameDisplay {
public:
    virtual ~GameDisplay() = default;
    virtual void notify() = 0;
};

