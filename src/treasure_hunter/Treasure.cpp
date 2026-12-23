#include "Treasure.hpp"

Treasure::Treasure(GameArea& ga,Player& p) :Object{ ga },player(&p) {
	type = static_cast<TreasureType>(Random(0, 3));
	string = U"お宝\n";
	switch (type) {
	case TreasureType::coin:
      image.set_gif(*COIN_GIF);
	  width = 28;
	  height = 28;
		score = 10;
		string += U"銅貨: {:<3}pt"_fmt(score);
		break;
	case TreasureType::diamond:
      image.set_gif(*DIAMOND_GIF);
	  width = 32;
	  height = 32;
		score = 50;
		string += U"ダイアモンド: {:<3}pt"_fmt(score);
		break;
	case TreasureType::gold:
     image.set_gif(*GOLD_GIF);
	 width = 64;
	 height = 52;
		score = 100;
		string += U"金: {:<3}pt"_fmt(score);
		break;
	case TreasureType::present:
      image.set_gif(*PRESENT_GIF);
	  width = 32;
	  height = 32;
		score = Random(0, 100);
		string += U"プレゼント: {:<3}pt"_fmt(score);
		break;
	}
	pos = Point{ Random(width,ga.get_maze().w - width),Random(width,ga.get_maze().w - width) };
	set_width_height(width, width);
}

void Treasure::add_money_to_player() {
	player->add_money(score);
}
void Treasure::gif_update() {
    image.update();
}
void Treasure::update() {
	add_money_to_player();
}

void Treasure::draw() {
   image.draw(pos);
	
}
