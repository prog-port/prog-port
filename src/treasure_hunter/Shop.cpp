#include "Shop.hpp"

MoneyExchange::MoneyExchange(GameArea& ga, Player& p,Msglog& ml):player(p) ,msglog(ml){
	string = U"換金所: moneyをscoreに交換しますか\n";
	Rect gather = ga.get_gather();
	area = Rect{ int32(gather.centerX()),int32(gather.topY()),gather.w / 2 };
	button = none;
	font = FONT.get();
	exchanging = U"換金ちゅう";
	nomoney = U"お金が0です";
	sealing_red = SEALING_RED_TEXTURE.get();
}

bool MoneyExchange::player_isin() {
	if (area.contains(Circle{ player.get_player_area().center(),2 })) {
		return true;
	}
	if (exchanging_flag) {
		exchanging_flag = false;
	}
	return false;
}

void MoneyExchange::check_button_clicked() {
	if (button && button->leftClicked()) {
		if (not player.get_money()> 0) {
			msglog.add_string(nomoney);
			return;
		}
		msglog.add_string(exchanging);
		exchanging_flag = true;
	}
}

void MoneyExchange::pop_button(int32 offset_x, int32 offset_y) {
	if (player_isin()) {
		button = { offset_x,offset_y,100,50 };
	}
	else {
		button = none;
		change_string_flag = false;
		
	}
}



void MoneyExchange::update() {
	
	pop_button(800,800);
	check_button_clicked();
	if (player_isin() && not change_string_flag) {
		msglog.change_string(string);
		change_string_flag = true;
	}
	if (exchanging_flag) {
		int32 money = player.get_money();
		const double dt = Scene::DeltaTime();
		money -= dt * exchange_velocity;
		
		if (money < 0) {
			money = 0;
			msglog.delete_string(exchanging);
			
		}
		int32 diff = player.get_money() - money;
		player.add_score(diff);
		player.set_money(money);
	}

}

void MoneyExchange::draw() {
	sealing_red->drawAt(area.center());
	if (button) {
		if (button->mouseOver()) {
			button->draw(Palette::Darkred).drawFrame(2, Palette::Black);
		}
		else {
			button->draw(Palette::Crimson).drawFrame(2, Palette::Black);
		}
		(*font)(U"はい").drawAt(32, button->center(), Palette::Black);
	}
}


ShopItem::ShopItem(Msglog& m) :msglog(m) {

}

const Texture* ShopItem::get_image() const{
	return image;
}

const String ShopItem::get_string() const{
	return U"{} {}円 {}"_fmt(name, price, string);
}

const int32 ShopItem::get_price() const {
	return price;
}

TimeExtender::TimeExtender(GameStatus& g, Msglog& m) :ShopItem(m) ,gamestatus(g){
	time = 30s;
	name = U"時計";
	string = U"時間を延長";
	image = WATCH_TEXTURE.get();
	price = 100;
}

void TimeExtender::effect() {
	gamestatus.add_time(time);
	//msglog.change_string(string);
}

Torch::Torch(VisibleArea& va, Msglog& m) :ShopItem(m), visiblearea(va) {
	purchase = 3;
	name = U"たいまつ";
	string = U"任意の場所を照らす";
	image = TORCH_TEXTURE.get();
	price = 50;
}

void Torch::effect() {
	visiblearea.add_have_torch(purchase);
}

RiceBall::RiceBall(Player& p, Msglog& m) :ShopItem(m) ,player(p){
	price = 30;
	name = U"おにぎり";
	string = U"HPを1回復";
	image = RICE_BALL_TEXTURE.get();
}

void RiceBall::effect() {
	player.add_hp(1);
}

FireCharge::FireCharge(Msglog& m,Player& p) :ShopItem(m),player(p) {
	name = U"ファイアチャージ";
	image = FIRE_CHARGE_TEXTURE.get();
	purchase = 3;
	price = 300;
}
void FireCharge::effect() {
	player.add_have_firecharge(purchase);
}

Shop::Shop(GameArea& g, Msglog& m, Player& p, VisibleArea& v, GameStatus& gs) :player(p), msglog(m), timeextender(TimeExtender{ gs,msglog }), torch(Torch{ v, msglog }), firecharge(FireCharge{ msglog,p }), riceball(RiceBall{ p,msglog }){
	string = U"ショップ\n";
	Rect gather = g.get_gather();
	area = Rect{ int32(gather.leftX()),int32(gather.topY()),gather.w / 2 };
	font = FONT.get();
	button_time = none;
	button_torch = none;
	button_firecharge = none;
	button_riceball = none;
	nomoney = U"お金が足りません";
	buy = U"購入しました";
	sealing_blue = SEALING_BLUE_TEXTURE.get();
}

bool Shop::player_isin() {
	if (area.contains(Circle{ player.get_player_area().center(),2 })) {
		return true;
	}
	if (buy_flag) {
		buy_flag = false;
	}
	return false;
}

void Shop::pop_button_time(int32 offset_x, int32 offset_y) {
	if (player_isin()) {
		button_time = { offset_x,offset_y,50 };
	}
	else {
		button_time = none;
		change_string_flag = false;

	}
}
void Shop::pop_button_torch(int32 offset_x, int32 offset_y) {
	if (player_isin()) {
		button_torch = { offset_x,offset_y,50 };
	}
	else {
		button_torch = none;
		change_string_flag = false;

	}
}
void Shop::pop_button_firecharge(int32 offset_x, int32 offset_y) {
	if (player_isin()) {
		button_firecharge = { offset_x,offset_y,50 };
	}
	else {
		button_firecharge = none;
		change_string_flag = false;

	}
}
void Shop::pop_button_riceball(int32 offset_x, int32 offset_y) {
	if (player_isin()) {
		button_riceball = { offset_x,offset_y,50 };
	}
	else {
		button_riceball = none;
		change_string_flag = false;

	}
}


void Shop::buy_item(ShopItemIndex type) {
	int32 price;
	msglog.delete_col();
	switch (type) {
	case ShopItemIndex::TimeExtender:
		price = timeextender.get_price();
		break;
	case ShopItemIndex::Torch:
		price = torch.get_price();
		break;
	case ShopItemIndex::FireCharge:
		price = firecharge.get_price();
		break;
	case ShopItemIndex::RiceBall:
		price = riceball.get_price();
		break;
	}
	int32 money = player.get_money();
	if (money < price) {
		msglog.add_string(nomoney);
	}
	else {
		player.add_money(-price);
		msglog.add_string(buy);
		switch (type) {
		case ShopItemIndex::TimeExtender:
			timeextender.effect();
			break;
		case ShopItemIndex::Torch:
			torch.effect();
			break;
		case ShopItemIndex::FireCharge:
			firecharge.effect();
			break;
		case ShopItemIndex::RiceBall:
			riceball.effect();
			break;
		}
	}
}


void Shop::button_time_mouse() {
	if (button_time && button_time->mouseOver() && not add_string_flag) {
		msglog.add_string(timeextender.get_string());
		add_string_flag = true;
	}
	if (button_time && button_time->leftClicked()) {
		buy_item(ShopItemIndex::TimeExtender);
	}
}

void Shop::button_torch_mouse() {
	if (button_torch && button_torch->mouseOver() && not add_string_flag) {
		msglog.add_string(torch.get_string());
		add_string_flag = true;
	}
	if (button_torch && button_torch->leftClicked()) {
		buy_item(ShopItemIndex::Torch);
	}
}
void Shop::button_firecharge_mouse() {
	if (button_firecharge && button_firecharge->mouseOver() && not add_string_flag) {
		msglog.add_string(firecharge.get_string());
		add_string_flag = true;
	}
	if (button_firecharge && button_firecharge->leftClicked()) {
		buy_item(ShopItemIndex::FireCharge);
	}
}
void Shop::button_riceball_mouse() {
	if (button_riceball && button_riceball->mouseOver() && not add_string_flag) {
		msglog.add_string(riceball.get_string());
		add_string_flag = true;
	}
	if (button_riceball && button_riceball->leftClicked()) {
		if (player.get_hp() >= player.get_maxhp()) {
			msglog.delete_col();
			msglog.add_string(U"体力が満タンです");
		}
		else {
			buy_item(ShopItemIndex::RiceBall);
		}
		
	}
}

void Shop::button_arrangement(int32 offset_x, int32 offset_y) {
	for (int32 i = 0; i < 4; i++) {
		switch (static_cast<ShopItemIndex>(i)) {
		case ShopItemIndex::TimeExtender:
			pop_button_time(offset_x+60*i,offset_y);
			break;
		case ShopItemIndex::Torch:
			pop_button_torch(offset_x + 60 * i, offset_y);
			break;
		case ShopItemIndex::FireCharge:
			pop_button_firecharge(offset_x + 60 * i, offset_y);
			break;
		case ShopItemIndex::RiceBall:
			pop_button_riceball(offset_x + 60 * i, offset_y);
			break;
		}
	}
}

void Shop::change_add_flag() {
	if (add_string_flag) {
		if (button_time && button_torch && button_firecharge && button_riceball) {
			if (not button_time->mouseOver() && not button_torch->mouseOver() && not button_firecharge->mouseOver() && not button_riceball->mouseOver()) {
				add_string_flag = false;
				msglog.delete_col();
			}
		}
	}
}

void Shop::update() {
	if (player_isin() && not change_string_flag) {
		msglog.change_string(string);
		change_string_flag = true;
	}
	button_arrangement(700, 800);
	button_time_mouse();
	button_torch_mouse();
	button_firecharge_mouse();
	button_riceball_mouse();
	change_add_flag();
}

void Shop::draw() {
	if (button_time) {
		timeextender.get_image()->drawAt(button_time->center());
		button_time->drawFrame(2, Palette::Black);
	}
	if (button_torch) {
		torch.get_image()->drawAt(button_torch->center());
		button_torch->drawFrame(2, Palette::Black);
	}
	if (button_firecharge) {
		firecharge.get_image()->drawAt(button_firecharge->center());
		button_firecharge->drawFrame(2, Palette::Black);
	}
	if (button_riceball) {
		riceball.get_image()->drawAt(button_riceball->center());
		button_riceball->drawFrame(2, Palette::Black);
	}
	sealing_blue->drawAt(area.center());
}

