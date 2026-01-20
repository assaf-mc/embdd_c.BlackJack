#include "constants.h"

// **********

// ***** Game constants
const uint16_t INIT_CASH_AMOUNT = 1000;
const uint16_t INIT_POT_AMOUNT = 0;
const uint16_t MIN_POT_TO_BET = 0;
const uint16_t MIN_CASH_TO_BET = 10;
const uint16_t MIN_CASH_TO_BET_AFTER_DRAW = 0;
const uint16_t CASH_MULTIPLES_TO_BET = 10;
const uint8_t CARDS_TO_DRAW = 2;
const uint8_t _BLACK_JACK_ = 21;
const uint8_t MAX_DEALER_KEEP_DRAW = 17;
const uint8_t DEALER_LOSE_CASH_MULTIPLIER = 2;

const float BLACKJACK_MULTIPLIER = 1.5;

// ***** Message constants
const char OPENING_ASCII_ART_FAILED[] = "Opening an ASCII-ART file failed\n";
const char SHORT_STATE_MSG[] = "Player's cash: (%" PRIu16 "$), Pot amount: (%" PRIu16 "$)\n";
const char CURRENT_STATE_MSG[] = "Your cash stands for (%" PRIu16 "$).\nYou can bet in multiples of (%" PRIu16 "$) only upto your amount of cash.\n";
const char OUT_OF_CASH_MSG[] = "You're out of min. cash (%" PRIu16 " $) thus, the GAME IS OVER for you now; see you later on.\n";
const char WISH_TO_BET_AGAIN_MSG[] = "Do you wish to bet again (y/n) ?\n";
const char USER_QUITS_GAME_MSG[] = "You requested to quit the game. GAME IS OVER now; see you later on.\n";
const char INVALID_INPUT_MSG[] = "Your input is invalid, try again please...\n";
const char INVALID_OVER_BET_MSG[] = "You can't bet more than your cash %" PRIu16 "$.\n";
const char INVALID_MULTIPLES_MSG[] = "You can only bet in multiples of (%" PRIu16 "$)\n";
const char INVALID_MIN_BET_MSG[] = "Minimal bet w/o drawing first, is (%" PRIu16 "$)\n";
const char DECK_LACKS_OF_CARDS_MSG[] = "Deck lacks of cards; GAME IS OVER now; see you later on.\n";
const char YOU_LOSE_MSG[] = "YOU LOSE !\n";
const char DEALER_BUST_MSG[] = "DEALER BUST !\n";
const char PLAYER_BUST_MSG[] = "PLAYER BUST !\n";
const char TIE_MSG[] = "TIE !\n";
const char DEALER_WINS_MSG[] = "DEALER WINS !\n";
const char CARD_DRAW_FAILED_MSG[] = "Card failed to be drawned\n";
const char MEM_ALLOC_FAILED[] = "Failed to allocate memory !\n";