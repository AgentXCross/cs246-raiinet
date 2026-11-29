export module player;

import <memory>;
import <vector>;
import <string>;

import types;
import link;
import ability;


export class Player {
private:
    PlayerID id;
    std::vector<std::unique_ptr<Link>> links;
    std::vector<std::unique_ptr<Ability>> abilities;
    
    int downloaded_data{0};
    int downloaded_viruses{0};

    static const int num_links{8};
    static const int num_abilities{5};

    std::vector<bool> boosted{std::vector<bool>(num_links, false)};
    std::vector<bool> shielded{std::vector<bool>(num_links, false)};
    std::vector<bool> disguised{std::vector<bool>(num_links, false)};
    std::vector<bool> strengthened{std::vector<bool>(num_links, false)};

public:
    Player(
        PlayerID id,
        const std::vector<LinkSetup> &link_setup,
        const std::string &ability_setup
    );
    ~Player();

    Link *get_link(char id);

    Ability *get_ability(int id);
    const Ability *get_ability(int id) const;

    std::vector<Link *> get_links();
    std::vector<const Link *> get_links() const;
    
    bool has_won() const; // true if downloaded_data == 4
    bool has_lost() const; // true if downloaded_viruses == 4

    // Records a downloaded link by incrementing one of the downloaded fields
    // Does NOT remove the link from the board
    void download(Link *link);

    int get_downloaded_data() const;
    int get_downloaded_viruses() const;

    // Link decorations, these functions are need by Board (which holds raw pointers to links)
    Link *boost_link(char id);
    Link *shield_link(char id);
    Link *disguise_link(char id);
    Link *strengthen_link(char id);
};  
