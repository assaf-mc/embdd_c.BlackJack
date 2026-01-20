#ifndef BlackJackStructures
#define BlackJackStructures
#include <stdbool.h>

// **********

/*
Struct Card:
*/

typedef struct Card Card;
struct Card
{
    uint8_t data;
    Card *next;
};

// **********

/*
Struct CardList:
*/

typedef struct CardList CardList;
struct CardList
{
    Card *head, *tail;
    size_t len;
    uint16_t value;

};

// **********

/*
Struct GameState:
*/

typedef struct GameState GameState;
struct GameState
{
    uint16_t cash, pot, last_bet;
    bool is_card_drawn;
    CardList deck, dealer_hand, player_hand;    
    void (*print_state_assertion)(bool, const char *);
};

#endif