#pragma once
#include "Object.hpp"
#include "Player.hpp"

enum class ItemType {
	light,
	plus_power,
	up_hp,
	rice_ball
};
class Item:public Object {
	ItemType type;
	Player* player;
	int32 score = 5;
	const Texture* image;
public:
	Item(GameArea& gamearea,Player& p);
	void add_score_to_player();
	void update() override;
	void draw() override;
};
