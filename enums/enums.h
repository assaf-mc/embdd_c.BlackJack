#ifndef BlackJackEnums
#define BlackJackEnums

// ***** Cards' suits enum values
typedef enum
{
	HEARTS = 1,
	CLUBS = 1 << 1,
	DIAMONDS = 1 << 2,
	SPADES = 1 << 3,

} suits_t;

#endif