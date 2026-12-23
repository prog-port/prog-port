#pragma once
#include "Object.hpp"
#include "Player.hpp"


enum class TreasureType {
	coin,
	diamond,
	gold,
	present
};
class Treasure :public Object {
	int32 score;
	int32 height;
	TreasureType type;
	Player* player;
   GIFPlayer image;
public:
	Treasure(GameArea& ga,Player& p);
	void add_money_to_player();
	void update();
	void gif_update();
	void draw();
};
