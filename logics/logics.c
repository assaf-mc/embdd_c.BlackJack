#include "logics.h"

// **********

// Logics constants

// Constant rray of suits
const uint8_t ARR_SUITS[] = {HEARTS, CLUBS, DIAMONDS, SPADES};

// Symbols, black suits: \u2665 Hearts, \u2663 Clubs, \u2666 Diamonds, \u2660 Spade
// Symbols, red suits:   \u2661 Hearts, \u2667 Clubs, \u2662 Diamonds, \u2664 Spade
// Constants array of suits ANSI symbols
const char *ARR_SUITS_SYMBOLS[] = {"\u2665", "\u2667", "\u2666", "\u2664"};

// Constant array of card rank names
const char ARR_RANKS[] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'X', 'J', 'Q', 'K'};

// Constants no. of bits to shift for card rank/suits
const uint8_t BITS_TO_SHIFT = 4;

// **********

/*
    Function that receieves pointer to any deck, and initializes it
    input params:
                    CardList pointer to deck list

    returns:
                    void

*/

void init_cardlist(CardList *src_deck_of_cards)
{
    // Init deck head, tail, length and value
    src_deck_of_cards->head = src_deck_of_cards->tail = NULL;
    src_deck_of_cards->len = 0;
    src_deck_of_cards->value = 0;
}

// **********

/*

    Function that receieves pointer to any deck, and fill it with standard 52 cards deck (ranks * suits)
    input params:
                    CardList pointer to deck

    returns:
                    void

*/

void fill_deck(CardList *deck, void (*assert_null_value)(bool condition))
{
    // Each rank in array of ranks...
    for (size_t irank = 0; irank < sizeof(ARR_RANKS); irank++)
        // Each suit in array of suits
        for (size_t isuit = 0; isuit < sizeof(ARR_SUITS); isuit++)
        {
            // Create allocate card in memory, set it's rank/suits and returns card pointer
            Card *card = card_new(irank, isuit);

            assert_null_value(card == NULL);

            // push new card into deck
            card_push(deck, card);
        }
}

// **********

/*
    Function that receieves pointer to source and dest deck,
    and move all cards from source to dest deck
    input params:
                    CardList pointer to source deck
                    CardList pointer to destination deck

    returns:
                    void

*/

void move_deck(CardList *srcDeck, CardList *destDeck)
{
    Card *src = srcDeck->head;

    if (src != NULL)
    {
        for (size_t i = 0; i < srcDeck->len && src->next != NULL; i++)
        {
            destDeck->tail = src;
            destDeck->tail->next = NULL;
            srcDeck->head = srcDeck->head->next;
        }
    }
}

// **********

/*
    Function that receieves card rank and card suits,
    allocates memory for that card, sets its data and return its pointer
    input params:
                    size_t rank
                    size_t suit

    returns:
                    Card pointer
*/

Card *card_new(size_t rank, size_t suit)
{
    // Allocate new pointer for card
    Card *card = malloc(sizeof(Card));

    if (card == NULL)
    {
        return NULL;
    }

    // Set card data
    card->data = ARR_SUITS[suit] | ((rank + 1) << BITS_TO_SHIFT);

    // Next of card is NULL by default
    card->next = NULL;

    return card;
}

// **********

/*
    Function that receieves pointer to dest. deck and pointer of card to push into,
    add the card to the end of the dest. deck
    input params:
                    CardList pointer to dest. deck
                    Card pointer to card to push into the deck

    returns:
                    void

*/

void card_push(CardList *dst_deck_of_cards, Card *card_to_push)
{
    if (dst_deck_of_cards->head == NULL && dst_deck_of_cards->tail == NULL)
    {
        dst_deck_of_cards->head = card_to_push;
        dst_deck_of_cards->tail = card_to_push;
    }
    else
    {
        dst_deck_of_cards->tail->next = card_to_push;
        dst_deck_of_cards->tail = dst_deck_of_cards->tail->next;
    }
    // Add card rank to deck value (sum) and advance the len of the deck
    dst_deck_of_cards->value += get_rank(card_to_push, true);
    dst_deck_of_cards->len++;
}

// **********

/*
    Function that receieves pointer to dest. deck and randomally draw out selected card
    input params:
                    CardList pointer to source deck
    returns:
                    Card pointer to selcted card

*/

Card *card_draw(CardList *src_deck_of_cards)
{
    size_t card_pos = rand() % src_deck_of_cards->len;
    Card *card_drawn = card_remove_at(src_deck_of_cards, card_pos);

    return card_drawn;
}

// **********

/*
    Function that receieves pointer to source deck and position of card in the deck
    the function removes the card from the deck by returns its pointer
    input params:
                    CardList pointer to source deck
                    size_t card position

    returns:
                    Card pointer to removed card

*/

Card *card_remove_at(CardList *src_deck, size_t card_pos)
{
    Card *curr_iter = src_deck->head;
    Card *prev_iter = NULL;

    // If move head to point next card and return the curr_iter (points to head)
    if (card_pos == 0)
    {
        src_deck->head = src_deck->head->next;
    }
    // otherwise - iterate deck until reaching the card_pos...
    else
    {
        for (size_t i = 0; i < card_pos && curr_iter->next != NULL; i++)
        {
            // Set prev_iter to curr_iter and advance curr_iter to next card
            prev_iter = curr_iter;
            curr_iter = curr_iter->next;
        }

        // If curr_iter isn't at the last node, connect prev_iter->next to next node of curr_iter (skip current node)
        // otherwise - set prev_iter->next to null (end of deck)
        prev_iter->next = curr_iter != NULL ? curr_iter->next : NULL;
    }

    Card *ret_card = curr_iter;
    if (card_pos == src_deck->len)
    {
        ret_card = src_deck->tail = prev_iter;
    }
    // Decrease amount of cards in deck and also it rank from deck value
    src_deck->value -= get_rank(ret_card, true);
    src_deck->len--;

    // If card_pos is last, return prev_iter (last) otherwise return curr_iter (current)
    return ret_card;
}

// **********

/*
    Function that receieves pointer to Card and boolean value that indicates
    if the card belongs to dealer deck, in order to hide it
    input params:
                    Card pointer to card to get its name
                    Boolean value that indicates if card belongs to dealer deck or not

    returns:
                    Char - the name of the card with it's graphic symbol

*/

char *get_card_name(Card *card, bool is_dealer_card)
{
    // Return '?' instead of card name if card belongs to dealer deck
    // hide its real value
    if (is_dealer_card)
    {
        return "????????";
    }
    else
    {
        // Allocate memory for card name
        char *str_card = malloc(sizeof(char) * 20);

        if (str_card == NULL)
        {
            exit(EXIT_FAILURE);
        }

        // Get card true rank
        uint8_t rank = get_rank(card, true) - 1;

        // Copy and concatincate card rank name and card suit graphic symbol
        strcpy(str_card, get_rank_name(ARR_RANKS[rank]));
        strcat(str_card, get_suit_str(card->data));

        return str_card;
    }
}

// **********

/*
    Function that receieves pointer to card
    and boolean value that indicates if to return true card rank
    or game rank (cards above 10 return 10)

    input params:
                    Card pointer to source card
                    Boolean value that indicates what rank to return ? (game or true value)

    returns:
                    uint8_t value of the card

*/

uint8_t get_rank(Card *card, bool use_real_rank)
{
    // Shifts back the card's value (upper bits)
    uint8_t ret_rank = card->data >> BITS_TO_SHIFT;

    // If rank is Jack/Queen/King - return 10 otherwise - return rank
    ret_rank = !use_real_rank && ret_rank > 10 ? 10 : ret_rank;

    return ret_rank;
}

// **********

/*
    Function that receieves char of card from array of ranks
    and return friendly displayed card name

    input params:
                    char card rank

    returns:
                    pointer to char > friendly card name

*/

char *get_rank_name(char name)
{
    switch (name)
    {
    case 'A':
        return "Ace of ";
    case 'X':
        return "10 of ";
    case 'J':
        return "Jack of ";
    case 'Q':
        return "Queen of ";
    case 'K':
        return "King of ";
    default:
    {
        // If card char is one of the nums < 10,
        // allocate memory for num. char
        char *tmpstr = malloc(sizeof(char) * 15);

        if (tmpstr == NULL)
        {
            exit(EXIT_FAILURE);
        }

        tmpstr[0] = name;
        tmpstr[1] = '\0';

        // Concatinate "of" to the char num.
        strcat(tmpstr, " of ");

        return tmpstr;
    }
    }
}

// **********

/*
    Function that receieves constant of card data and
    return constant friendly name of the suit from the array of suits symbols

    input params:
                    const uint8_t card data (rank/suit)

    returns:
                    const pointer of char > friendly name of the card suit (it symbol)

*/

const char *get_suit_str(const uint8_t data)
{
    // reset last upper bits to get suit only
    size_t i = 0;
    uint8_t tmp = data & 15;

    // Locate the bit that is ON in the mask
    for (; i < BITS_TO_SHIFT; i++)
        if (tmp & (1 << i))
            break;

    // return the correct ANSI suit symbol from array of suit symbols
    return ARR_SUITS_SYMBOLS[i];
}

// **********

/*
    Function that receieves pointer to CardList deck, and clear that deck
    by freeing it's memory

    input params:
                    CardList pointer to deck
    returns:
                    void

*/

void clear_cardlist(CardList *deck)
{
    size_t listLen = deck->len;
    for (size_t i = 0; i < listLen; i++)
    {
        Card *iter = deck->head;

        if (iter != NULL)
        {
            deck->head = deck->head->next;
            free(iter);
            iter = NULL;
            deck->len--;
        }
    }
    deck->head = deck->tail = NULL;
}