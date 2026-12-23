#include "Item.hpp"

Item::Item(GameArea& gamearea, Player& p) : Object( gamearea,32 ),player(&p) {
	type = static_cast<ItemType>(Random(0, 3));
	string = U"アイテム\n";
	switch (type) {
	case ItemType::light:
		image = LIGHT_TEXTURE.get();
		string += U"視界を少し広げる";
		break;
	case ItemType::plus_power:
		image = PLUS_POWER_TEXTURE.get();
		string += U"攻撃力を少し上げる";
		break;
	case ItemType::up_hp:
		image = UP_HP_TEXTURE.get();
		string += U"HPを1回復";
		break;
	case ItemType::rice_ball:
		image = RICE_BALL_TEXTURE.get();
		string += U"最大HPを1上げる";
		break;
	}
	string += U"\tボーナス+5pt";
}

void Item::add_score_to_player() {
	player->add_score(score);
}


void Item::update() {
	add_score_to_player();
	switch (type) {
	case ItemType::light:
		player->add_light(1);
		break;
	case ItemType::plus_power:
		player->add_power(1);
		break;
	case ItemType::up_hp:
		player->add_maxhp(1);
		break;
	case ItemType::rice_ball:
		player->add_hp(1);
		break;
	}
	
}

void Item::draw() {
	image->draw(pos);
}
