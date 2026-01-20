/*
    Assaf McMille / 27/05/2025

    BlackJackSim - Is a terminal-based game of black jack between a human player and a
    computer controlled dealer.

    This project designed into well-seperated layers;
    Program layer (presentation) - control the game and display game messages
    Logics layer - most of the game logics
    Definitions layer include structures, enums and constants definitions

*/

#include <stdio.h>
#include "logics/logics.h"

// **********

/*
    Defines macro to clear ANSI screen
*/
#define clrscr printf("\033[2J\033[2H");

// **********

/*
    Local function prototypes
*/

void game_initialization(GameState *);
void game_betting(GameState *);
void game_initial_deal(GameState *);
void game_black_jack_check(GameState *);
void game_hit_or_stand(GameState *);

void game_reset_cards(GameState *);
void game_dealer_draw(GameState *);
void game_is_over(const char *, GameState *);

/*
    Print functions
*/

void game_display_header(void);
void game_assert_check_state(bool, const char *);
void game_assert_null_value(bool);
void game_assert_game_state(const GameState);
void game_assert_print_deck(const CardList);

// **********

/*
    Main program Controller
*/

int main(void)
{
    // Define and init GameState structure
    GameState game_state = {.deck = {.len = 0}, .dealer_hand = {.len = 0}, .player_hand = {.len = 0}};

    clrscr;

    // Displays game header
    game_display_header();

    // Phase 1. - Game initialization
    game_initialization(&game_state);

    while (true)
    {
        // Phase 2. - Betting
        game_betting(&game_state);

        // Phase 3. - Initial deal
        game_initial_deal(&game_state);

        // Phase 4. - BlackJack check
        game_black_jack_check(&game_state);

        // If game not previously reset card
        if (game_state.dealer_hand.len > 0 && game_state.player_hand.len > 0)
        {
            // Phase 5. - Hit or stand
            game_hit_or_stand(&game_state);
        }
    }

    return EXIT_SUCCESS;
}

// **********

/*
    Function that read an ASCII-ART text file and displays it to terminal
    input params:
                    None

    returns:
                    void

*/

void game_display_header(void)
{
    FILE *fptr;

    fptr = fopen("blackjackart.txt", "r");
    char line[100];

    game_assert_check_state(fptr == NULL, OPENING_ASCII_ART_FAILED);

    while (fgets(line, 100, fptr))
    {
        printf("%s", line);
    }

    fclose(fptr);
    fptr = NULL;
}

// **********

/*
    Phase 1. - Game initialization
    Function that receieves pointer to GameState and initilizes it
    input params:
                    Gamestate pointer to GameState structure

    returns:
                    void

*/

void game_initialization(GameState *game_state)
{
    // Init. random numbers generator
    srand(time(NULL));

    // Init default cash, pot amounts, draw state and last bet amount
    game_state->cash = INIT_CASH_AMOUNT;
    game_state->pot = INIT_POT_AMOUNT;
    game_state->is_card_drawn = false;
    game_state->last_bet = 0;

    // Init deck, dealer_hand, player_hand
    init_cardlist(&game_state->deck);
    init_cardlist(&game_state->dealer_hand);
    init_cardlist(&game_state->player_hand);

    //...and, fill deck with cards
    fill_deck(&game_state->deck, game_assert_null_value);

    // Init pointers to action functions
    game_state->print_state_assertion = game_assert_check_state;
}

// **********

/*
    Phase 2. - Betting
    Function that receieves pointer to GameState and let the player bet with his cash
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/

void game_betting(GameState *game_state)
{
    char msg[100];
    uint16_t curr_bet = 0;

    // Print current cash and pot
    printf(SHORT_STATE_MSG, game_state->cash, game_state->pot);

    // Set a message that if player is out of minimum cash
    sprintf(msg, OUT_OF_CASH_MSG, game_state->cash);

    // If pot is less than minimum value or if pot and also the
    // cash are less than the minimum, game over
    if (game_state->pot <= MIN_POT_TO_BET && game_state->cash < MIN_CASH_TO_BET)
    {
        game_is_over(msg, game_state);
    }

    // Let player input his bet, loop until the bet value if valid
    while (true)
    {
        printf(CURRENT_STATE_MSG, game_state->cash, CASH_MULTIPLES_TO_BET);
        int result = scanf(" %" SCNu16, &curr_bet);

        // Clear standard input buffer for next input
        fflush(stdin);

        // Invalid input... (not a number i.e)
        if (result == 0)
        {
            printf(INVALID_INPUT_MSG);
        }
        else
        {
            // Valid input, bet is in required multiples, bet less than equal cash but greater than min. cash to bet after draw
            if (curr_bet % CASH_MULTIPLES_TO_BET == 0 && curr_bet <= game_state->cash && curr_bet > MIN_CASH_TO_BET_AFTER_DRAW)
            {
                game_state->cash -= curr_bet;
                game_state->pot += curr_bet;
                game_state->last_bet = curr_bet;

                break;
            }
            // Valid input, bet is minimal but not after card draw or,
            // min. bet is greater-or-equal to min. cash to bet (in case of invalid constant value)
            else if ((curr_bet <= MIN_CASH_TO_BET_AFTER_DRAW && !game_state->is_card_drawn) || (MIN_CASH_TO_BET_AFTER_DRAW >= MIN_CASH_TO_BET))
            {
                printf(INVALID_MIN_BET_MSG, MIN_CASH_TO_BET_AFTER_DRAW);
            }
            // Valid input, bet is in required multiples, but bet is over-cashed
            else if (curr_bet % CASH_MULTIPLES_TO_BET == 0 && curr_bet > game_state->cash)
            {
                printf(INVALID_OVER_BET_MSG, game_state->cash);
            }
            // Valid input, bet isn't in required multiples, but bet less than equal cash
            else if (curr_bet % CASH_MULTIPLES_TO_BET != 0 && curr_bet <= game_state->cash)
            {
                printf(INVALID_MULTIPLES_MSG, CASH_MULTIPLES_TO_BET);
            }
            // otherwise...
            else
            {
                printf(INVALID_INPUT_MSG);
            }
        }
    }
    puts("--------------------");
}

// **********

/*
    Phase 3. - Initial cards deal
    Function that receieves pointer to GameState and draw cards into player deck
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/

void game_initial_deal(GameState *game_state)
{
    // Format for text message (fix width)
    const char TXT_FORMAT[] = "%-18s";
    Card *card;

    // Check if deck contains at least 2 * card to draw to each of the decks
    // if not, end the game
    if (game_state->deck.len < 2 * CARDS_TO_DRAW)
    {
        game_is_over(DECK_LACKS_OF_CARDS_MSG, game_state);
    }

    // Print dealer hand
    printf("Dealer hand:   ");
    for (size_t i = 0; i < CARDS_TO_DRAW; i++)
    {
        // Draw random card from deck into dealer deck
        card = card_draw(&game_state->deck);

        game_assert_check_state(card == NULL, CARD_DRAW_FAILED_MSG);

        // ...and push card into dealer deck, prints only the first card info.
        card_push(&game_state->dealer_hand, card);
        printf(TXT_FORMAT, get_card_name(card, i > 0));
    }

    // Print player hand
    printf("\nPlayer hand:   ");
    for (size_t i = 0; i < CARDS_TO_DRAW; i++)
    {
        // Draw random card from deck into player deck
        card = card_draw(&game_state->deck);

        game_assert_check_state(card == NULL, CARD_DRAW_FAILED_MSG);

        // ...and push card into player deck, prints the card info.
        card_push(&game_state->player_hand, card);
        printf(TXT_FORMAT, get_card_name(card, false));
    }
    puts("");
}

// **********

/*
    Phase 4. - BlackJack check
    Function that receieves pointer to GameState and checks for BlackJack
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/

void game_black_jack_check(GameState *game_state)
{
    // Check if player deck's value equals to black jack
    if (game_state->player_hand.value == _BLACK_JACK_)
    {
        char *msg = "==================\n* ! BLACK JACK ! *\n==================\n";

        printf("%s", msg);
        game_state->cash += (game_state->pot * BLACKJACK_MULTIPLIER + game_state->last_bet);
        game_state->pot = INIT_POT_AMOUNT;
        game_reset_cards(game_state);
    }
}

// **********

/*
    Phase 5. - Hit or stand
    Function that receieves pointer to GameState and let player to decide ot to draw again or to stand
    and pass the turn to dealer
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/

void game_hit_or_stand(GameState *game_state)
{
    // Loop until player input valid values (hIT/sTAND)
    while (true)
    {
        printf("Press 'h' to HIT, or 's' to 'STAND'\n");
        int choice = getc(stdin);

        // Player hit - 'h'
        if (choice == 'H' || choice == 'h')
        {
            // Draw card from deck into player's deck
            Card *drawn_card = card_draw(&game_state->deck);

            // ...and push card into player deck
            if (drawn_card != NULL)
            {
                game_state->is_card_drawn = true;
                card_push(&game_state->player_hand, drawn_card);

                if (game_state->player_hand.value > _BLACK_JACK_)
                {
                    printf(PLAYER_BUST_MSG);
                    game_reset_cards(game_state);
                }
            }

            break;
        }
        else if (choice == 's' || choice == 'S')
        {
            // Pass to dealer draw
            game_dealer_draw(game_state);
            break;
        }
        else
        {
            printf(INVALID_INPUT_MSG);
        }
    }
}

// **********

/*
    Phase 6. - Dealer draw
    Function that receieves pointer to GameState and draw cards into dealer deck
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/

void game_dealer_draw(GameState *game_state)
{
    // Retrieve each curr. players' hand value
    uint16_t dlrhand = game_state->dealer_hand.value, plrhand = game_state->player_hand.value;

    // If dealer hand's value is greater than player hand's value, player loses game
    if (dlrhand > plrhand)
    {
        game_is_over(YOU_LOSE_MSG, game_state);
    }
    else
    {
        // If dealer hand's value doesn't reach the max. value for dealer to draw, keep draw one more card...
        if (dlrhand < MAX_DEALER_KEEP_DRAW && dlrhand < _BLACK_JACK_)
        {
            Card *card_drawn = card_draw(&game_state->deck);
            card_push(&game_state->dealer_hand, card_drawn);
        }
        // If dealer hand's value is over the black jack value - dealer loses the game
        else if (dlrhand > _BLACK_JACK_)
        {
            printf(DEALER_BUST_MSG);
            game_state->cash += DEALER_LOSE_CASH_MULTIPLIER * game_state->cash;
            game_state->pot = INIT_POT_AMOUNT;
        }
        // If dealer hand's value is less-equal black jack and equal to players hand -> tie
        else if (dlrhand <= _BLACK_JACK_ && dlrhand == plrhand)
        {
            printf(TIE_MSG);
            // reset cards
        }
        else if (dlrhand <= _BLACK_JACK_ && dlrhand > plrhand)
        {
            printf(DEALER_WINS_MSG);
            game_state->pot = INIT_POT_AMOUNT;
            // reset cards
        }
    }
}

// **********

/*
    Phase 7. - Reset cards
    Function that receieves pointer to GameState and ρεσετ decks state
    input params:
                    GameState pointer to GameState structure

    returns:
                    void

*/
void game_reset_cards(GameState *game_state)
{
    // Move dealer hand cards' back to deck
    move_deck(&game_state->dealer_hand, &game_state->deck);

    // Move player hand cards' back to deck
    move_deck(&game_state->player_hand, &game_state->deck);

    // Reset game
    game_state->is_card_drawn = false;

    // If the cash is less than minimum cash to play, game is over
    if (game_state->cash < MIN_CASH_TO_BET)
    {
        char msg[100];
        sprintf(msg, OUT_OF_CASH_MSG, game_state->cash);
        game_is_over(msg, game_state);
    }
    // Otherwize, ask player to play again
    else
    {
        while (true)
        {
            printf(WISH_TO_BET_AGAIN_MSG);
            int choice = getc(stdin);

            if (choice == 'N' || choice == 'n')
            {
                game_is_over(USER_QUITS_GAME_MSG, game_state);
            }
            break;
        }
    }
}

// **********

/*
    Function that force ending the program for any occasions of false condition,
             usually when unexpected error occured
             Function is also pointed in GameState structure to allow callback from anywhere in the program

    input params:
                bool condition - a boolean condition that if it doesn't take place, terminate the program displaying a message
                const pointer to char error_message - given const pointer to message

    returns:
                void

*/

void game_assert_check_state(bool condition, const char *error_message)
{
    if (!condition)
    {
        if (error_message != NULL)
        {
            fprintf(stderr, "%s\n", error_message);
        }

        exit(EXIT_FAILURE);
    }
}

// **********

void game_assert_null_value(bool condition)
{
    if (!condition)
    {
        printf(MEM_ALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
}

// **********

/*
    Function that end the game for any occasions that is require game over
    input params:
                const char message - to display when game is over
                pointer to GameState structure

    returns:
                void

*/

void game_is_over(const char *message, GameState *game_state)
{
    // Clear decks one-by-one to release previously allocated memory
    clear_cardlist(&game_state->deck);
    clear_cardlist(&game_state->dealer_hand);
    clear_cardlist(&game_state->player_hand);

    // Reset cash, pot and last bet amounts
    game_state->cash = game_state->pot = game_state->last_bet = INIT_POT_AMOUNT;

    // ...and display game over message
    printf("%s", message);

    // Terminate program in success
    exit(EXIT_SUCCESS);
}

// **********

/*
    Function that receieves GameState and prints current Cash, Pot, and all game decks
    input params:
                    GameState structure

    returns:
                    void

*/

void game_assert_game_state(const GameState game_state)
{
    printf("Game State:\n~~~~~~~~~~~\n");
    printf("Cash: %" PRIu16 ", Pot: %" PRIu16 "\n", game_state.cash, game_state.pot);

    // Print game deck, dealer deck and player deck
    printf("Deck:\t\t");
    game_assert_print_deck(game_state.deck);
    printf("Dealer Deck:\t");
    game_assert_print_deck(game_state.dealer_hand);
    printf("Player Deck:\t");
    game_assert_print_deck(game_state.player_hand);
}

// **********

/*
    Function that receieves any cardlist deck, and pretty prints its cards
    input params:
                    const CardList deck

    returns:
                    void

*/

void game_assert_print_deck(const CardList deck)
{
    // First, point to the head of the deck
    Card *currCard = deck.head;

    if (deck.len == 0)
    {
        printf("%-20s\n", "Empty;");
        return;
    }

    // Loop over deck cards
    for (size_t i = 0; i < deck.len && currCard != NULL; i++)
    {
        // Print card details (rank and suit graphic)
        printf("%-20s", get_card_name(currCard, false));

        // Prettify and align cards
        if ((i + 1) % 4 == 0)
            printf("\n\t\t");

        // Iterate to the next card
        currCard = currCard->next;
    }
    puts("");
}