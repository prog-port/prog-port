#include "Game.hpp"
#include "Objects.hpp"
#include "common.hpp"





//基底でスポーン、それを敵おたからへと派生、アイテムも
//アイテム案はダウジング、表示、視界確保、速度上昇、無敵など









void Main() {
	
	FONT = std::make_unique<Font>(Font{ 32, U"example/font/DotGothic16/DotGothic16-Regular.ttf", FontStyle::Bitmap });
	FONT_BOLD = std::make_unique<Font>(Font{ 80, U"example/font/DotGothic16/DotGothic16-Regular.ttf", FontStyle::BoldBitmap });
    LIGHT_TEXTURE = std::make_unique<Texture>(U"App/light.png");
  PLUS_POWER_TEXTURE = std::make_unique<Texture>(U"App/plus_power.png");
    UP_HP_TEXTURE = std::make_unique<Texture>(U"App/up_hp.png");
    RICE_BALL_TEXTURE = std::make_unique<Texture>(U"App/rice_ball.png");
    WATCH_TEXTURE = std::make_unique<Texture>(U"App/watch.png");
    TORCH_TEXTURE = std::make_unique<Texture>(U"App/torch.gif");
  TREE_TEXTURE = std::make_unique<Texture>(U"App/tree.png");
 FIRE_CHARGE_TEXTURE = std::make_unique<Texture>(U"App/firecharge.png");
    SWORD_TEXTURE = std::make_unique<Texture>(U"App/sword.png");
  ROCK_TEXTURE = std::make_unique<Texture>(U"App/rock.png");
    ROCK_BROKEN_TEXTURE = std::make_unique<Texture>(U"App/rock_broken.png");
  GROUND_TEXTURE = std::make_unique<Texture>(U"App/ground.png");
    ARROW_TEXTURE = std::make_unique<Texture>(U"App/arrow.png");
  PATH_TEXTURE = std::make_unique<Texture>(U"App/path.png");
  TILE_TEXTURE = std::make_unique<Texture>(U"App/tile.png");
    BRICK_TEXTURE = std::make_unique<Texture>(U"App/brick.png");
    LAST_PATH_TEXTURE = std::make_unique<Texture>(U"App/last_path.png");
  SEALING_BLUE_TEXTURE = std::make_unique<Texture>(U"App/sealing_blue.png");
    SEALING_RED_TEXTURE = std::make_unique<Texture>(U"App/sealing_red.png");
  CURTAIN_BOTTOM_TEXTURE = std::make_unique<Texture>(U"App/curtain_bottom.png");
    CURTAIN_TEXTURE = std::make_unique<Texture>(U"App/curtain.png");
   COIN_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/coin.gif"));
	DIAMOND_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/diamond.gif"));
	GOLD_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/gold.gif"));
	PRESENT_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/present.gif"));
	TORCH_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/torch.gif"));
	FLAME_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/flame.gif"));
	SLIME_RED_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif"));
	SLIME_ORANGE_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 30.0));
	SLIME_YELLOW_GIF= std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 60.0));
	SLIME_GREEN_GIF=std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 120.0));
	SLIME_CYAN_GIF= std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 180.0));
	SLIME_BLUE_GIF= std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 240.0));
	SLIME_PURPLE_GIF= std::make_unique<GIFTexture>(gif_to_texture(U"App/slime.gif", 300.0));
	PLAYER_FRONT_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/player_front.gif"));
	PLAYER_LEFT_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/player_left.gif"));
	PLAYER_BACK_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/player_back.gif"));
	PLAYER_RIGHT_GIF = std::make_unique<GIFTexture>(gif_to_texture(U"App/player_right.gif"));
	ANIMATED_TORCH_TEXTURE = std::make_unique<GIFPlayer>(*TORCH_GIF);
	COIN_TEXTURE = std::make_unique<GIFPlayer>(*COIN_GIF);
	DIAMOND_TEXTURE = std::make_unique<GIFPlayer>(*DIAMOND_GIF);
	GOLD_TEXTURE = std::make_unique<GIFPlayer>(*GOLD_GIF);
	PRESENT_TEXTURE = std::make_unique<GIFPlayer>(*PRESENT_GIF);
	SLIME_RED_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_RED_GIF);
	SLIME_ORANGE_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_ORANGE_GIF);
	SLIME_YELLOW_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_YELLOW_GIF);
	SLIME_GREEN_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_GREEN_GIF);
	SLIME_CYAN_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_CYAN_GIF);
	SLIME_BLUE_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_BLUE_GIF);
	SLIME_PURPLE_TEXTURE = std::make_unique<GIFPlayer>(*SLIME_PURPLE_GIF);
	PLAYER_FRONT_TEXTURE=std::make_unique<GIFPlayer>(*PLAYER_FRONT_GIF);
	PLAYER_LEFT_TEXTURE = std::make_unique<GIFPlayer>(*PLAYER_LEFT_GIF);
	PLAYER_RIGHT_TEXTURE = std::make_unique<GIFPlayer>(*PLAYER_RIGHT_GIF);
	PLAYER_BACK_TEXTURE = std::make_unique<GIFPlayer>(*PLAYER_BACK_GIF);
	setback();
	GameArea gamearea;
	Msglog msglog;
	Player player{ 300,300,msglog};
	GameStatus gamestatus{};
	Objects objects{ gamearea,player,msglog,gamestatus };
	VisibleArea visiblearea{ gamearea,player,objects,msglog };
	Shop shop{ gamearea,msglog,player,visiblearea,gamestatus };
	MoneyExchange moneyexchange{ gamearea,player,msglog };
	Game game{ player,gamearea,visiblearea, gamestatus,objects,msglog,shop,moneyexchange };

	while (System::Update()) {
		double dt = Scene::DeltaTime();
		transforme_update_draw(game, dt);
	}
   SLIME_RED_GIF.reset();
	SLIME_ORANGE_GIF.reset();
	SLIME_YELLOW_GIF.reset();
	SLIME_GREEN_GIF.reset();
	SLIME_CYAN_GIF.reset();
	SLIME_BLUE_GIF.reset();
	SLIME_PURPLE_GIF.reset();
	COIN_GIF.reset();
	DIAMOND_GIF.reset();
	GOLD_GIF.reset();
	PRESENT_GIF.reset();
	FONT.reset();
	FONT_BOLD.reset();
	LIGHT_TEXTURE.reset();
	PLUS_POWER_TEXTURE.reset();
	UP_HP_TEXTURE.reset();
	RICE_BALL_TEXTURE.reset();
	WATCH_TEXTURE.reset();
	TORCH_TEXTURE.reset();
	TREE_TEXTURE.reset();
	FIRE_CHARGE_TEXTURE.reset();
	SWORD_TEXTURE.reset();
	COIN_GIF.reset();
	DIAMOND_GIF.reset();
	GOLD_GIF.reset();
	PRESENT_GIF.reset();
	COIN_TEXTURE.reset();
	DIAMOND_TEXTURE.reset();
	GOLD_TEXTURE.reset();
	PRESENT_TEXTURE.reset();
	ROCK_TEXTURE.reset();
	TORCH_GIF.reset();
	FLAME_GIF.reset();
	ANIMATED_TORCH_TEXTURE.reset();
	ROCK_BROKEN_TEXTURE.reset();
	GROUND_TEXTURE.reset();
	ARROW_TEXTURE.reset();
	PATH_TEXTURE.reset();
	TILE_TEXTURE.reset();
	LAST_PATH_TEXTURE.reset();
	BRICK_TEXTURE.reset();
	SEALING_BLUE_TEXTURE.reset();
	SEALING_RED_TEXTURE.reset();
	CURTAIN_BOTTOM_TEXTURE.reset();
	CURTAIN_TEXTURE.reset();
	PLAYER_FRONT_GIF.reset();
	PLAYER_BACK_GIF.reset();
	PLAYER_LEFT_GIF.reset();
	PLAYER_RIGHT_GIF.reset();
	PLAYER_FRONT_TEXTURE.reset();
	PLAYER_BACK_TEXTURE.reset();
	PLAYER_LEFT_TEXTURE.reset();
	PLAYER_RIGHT_TEXTURE.reset();
}
