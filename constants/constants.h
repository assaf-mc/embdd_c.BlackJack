#ifndef BlackJackConstants
#define BlackJackConstants

// **********

#include <inttypes.h>

// **********

// ***** Game constants
extern const uint16_t INIT_CASH_AMOUNT; 
extern const uint16_t INIT_POT_AMOUNT; 
extern const uint16_t MIN_POT_TO_BET;
extern const uint16_t MIN_CASH_TO_BET;
extern const uint16_t MIN_CASH_TO_BET_AFTER_DRAW;
extern const uint16_t CASH_MULTIPLES_TO_BET;
extern const uint8_t CARDS_TO_DRAW;
extern const uint8_t _BLACK_JACK_;
extern const uint8_t MAX_DEALER_KEEP_DRAW;
extern const uint8_t DEALER_LOSE_CASH_MULTIPLIER;
extern const uint8_t ARR_SUITS[];
extern const char *ARR_SUITS_CHAR[];
extern const char ARR_RANKS[];
extern const float BLACKJACK_MULTIPLIER; 

// ***** Message constants
extern const char OPENING_ASCII_ART_FAILED[];
extern const char SHORT_STATE_MSG[];
extern const char CURRENT_STATE_MSG[];
extern const char OUT_OF_CASH_MSG[];
extern const char WISH_TO_BET_AGAIN_MSG[];
extern const char USER_QUITS_GAME_MSG[];
extern const char INVALID_INPUT_MSG[];
extern const char INVALID_OVER_BET_MSG[];
extern const char INVALID_MULTIPLES_MSG[];
extern const char INVALID_MIN_BET_MSG[];
extern const char DECK_LACKS_OF_CARDS_MSG[];
extern const char YOU_LOSE_MSG[];
extern const char DEALER_BUST_MSG[];
extern const char PLAYER_BUST_MSG[];
extern const char TIE_MSG[];
extern const char DEALER_WINS_MSG[];
extern const char CARD_DRAW_FAILED_MSG[];
extern const char MEM_ALLOC_FAILED[];



#endif