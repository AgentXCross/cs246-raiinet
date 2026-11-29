module gamedisplay;

bool GameDisplay::is_visible(const Link &link, PlayerID viewer) {
    PlayerID owner{};
    return (owner_of(link.get_id(), owner) && owner == viewer) ||
        link.is_revealed();
}

char GameDisplay::cell_symbol(const Board &board, Position pos) {
    const int row{pos.get_row()};
    const int col{pos.get_col()};
    const Link *link{board.link_at(row, col)};
    if (link != nullptr) return link->get_id();
    if (board.is_server_port(row, col)) return 'S';

    PlayerID firewall_owner{};
    if (board.firewall_at(row, col, firewall_owner)) return '#';
    return '.';
}
