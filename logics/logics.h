#ifndef BlackJackLogics
#define BlackJackLogics

// **********

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

// **********

#include "../structures/structures.h"
#include "../enums/enums.h"
#include "../constants/constants.h"

// **********

// Function prototypes
void init_cardlist(CardList *);
void fill_deck(CardList *, void (*)(bool));
void move_deck(CardList *, CardList *);
Card *card_new(size_t, size_t);
void card_push(CardList *, Card *);
Card *card_draw(CardList *);
Card *card_remove_at(CardList *, size_t);
char *get_card_name(Card *, bool);
uint8_t get_rank(Card *, bool);
char *get_rank_name(char);
const char *get_suit_str(const uint8_t);
void clear_cardlist(CardList *);

#endif