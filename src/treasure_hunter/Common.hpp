#pragma once


#include <Siv3D.hpp>

const int32 WIDTH = 1000;
const int32 HEIGHT = 900;
const String TITLE = U"TREASURE HUNTER";

void setback();

extern std::unique_ptr<Font> FONT;
extern std::unique_ptr<Font> FONT_BOLD;
extern std::unique_ptr<Texture> LIGHT_TEXTURE;
extern std::unique_ptr<Texture> PLUS_POWER_TEXTURE;
extern std::unique_ptr<Texture> UP_HP_TEXTURE;
extern std::unique_ptr<Texture> RICE_BALL_TEXTURE;
extern std::unique_ptr<Texture> WATCH_TEXTURE;
extern std::unique_ptr<Texture> TORCH_TEXTURE;
extern std::unique_ptr<Texture> TREE_TEXTURE;
extern std::unique_ptr<Texture> FIRE_CHARGE_TEXTURE;
extern std::unique_ptr<Texture> SWORD_TEXTURE;
extern std::unique_ptr<Texture> ROCK_TEXTURE;
extern std::unique_ptr<Texture> ROCK_BROKEN_TEXTURE;
extern std::unique_ptr<Texture> GROUND_TEXTURE;
extern std::unique_ptr<Texture> ARROW_TEXTURE;
extern std::unique_ptr<Texture> PATH_TEXTURE;
extern std::unique_ptr<Texture> TILE_TEXTURE;
extern std::unique_ptr<Texture> LAST_PATH_TEXTURE;
extern std::unique_ptr<Texture> BRICK_TEXTURE;
extern std::unique_ptr<Texture> SEALING_BLUE_TEXTURE;
extern std::unique_ptr<Texture> SEALING_RED_TEXTURE;
extern std::unique_ptr<Texture> CURTAIN_BOTTOM_TEXTURE;
extern std::unique_ptr<Texture> CURTAIN_TEXTURE;


class GIFTexture {
	const Array<Texture> textures;
	const Array<int32> delays;
public:
	GIFTexture() = default;
	GIFTexture(Array<Texture> t, Array<int32> i );
	const Array<Texture>& get_textures() const;
	const Array<int32>& get_delays() const;
	void draw(Vec2 pos,double scale=1.0) const;
	void draw(Point pos,double scale=1.0) const;
};

GIFTexture gif_to_texture(String path,double hue_shift=0.0);

extern std::unique_ptr<GIFTexture> COIN_GIF;
extern std::unique_ptr<GIFTexture> DIAMOND_GIF;
extern std::unique_ptr<GIFTexture> GOLD_GIF;
extern std::unique_ptr<GIFTexture> PRESENT_GIF;
extern std::unique_ptr<GIFTexture> TORCH_GIF;
extern std::unique_ptr<GIFTexture> FLAME_GIF;
extern std::unique_ptr<GIFTexture> SLIME_RED_GIF;
extern std::unique_ptr<GIFTexture> SLIME_ORANGE_GIF;
extern std::unique_ptr<GIFTexture> SLIME_YELLOW_GIF;
extern std::unique_ptr<GIFTexture> SLIME_GREEN_GIF;
extern std::unique_ptr<GIFTexture> SLIME_CYAN_GIF;
extern std::unique_ptr<GIFTexture> SLIME_BLUE_GIF;
extern std::unique_ptr<GIFTexture> SLIME_PURPLE_GIF;
extern std::unique_ptr<GIFTexture> PLAYER_FRONT_GIF;
extern std::unique_ptr<GIFTexture> PLAYER_LEFT_GIF;
extern std::unique_ptr<GIFTexture> PLAYER_RIGHT_GIF;
extern std::unique_ptr<GIFTexture> PLAYER_BACK_GIF;

class GIFPlayer {
    GIFTexture* gif = nullptr;
	double time=0;
public:
   GIFPlayer() = default;
	GIFPlayer(GIFTexture& g);
  void set_gif(GIFTexture& g);
	void update();
	void draw(Vec2 pos,double scale=1.0);
	void drawAt(Vec2 pos, double scale = 1.0);
};

extern std::unique_ptr<GIFPlayer> ANIMATED_TORCH_TEXTURE;
extern std::unique_ptr<GIFPlayer> COIN_TEXTURE;
extern std::unique_ptr<GIFPlayer> DIAMOND_TEXTURE;
extern std::unique_ptr<GIFPlayer> GOLD_TEXTURE;
extern std::unique_ptr<GIFPlayer> PRESENT_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_RED_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_ORANGE_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_YELLOW_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_GREEN_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_CYAN_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_BLUE_TEXTURE;
extern std::unique_ptr<GIFPlayer> SLIME_PURPLE_TEXTURE;
extern std::unique_ptr<GIFPlayer> PLAYER_FRONT_TEXTURE;
extern std::unique_ptr<GIFPlayer> PLAYER_LEFT_TEXTURE;
extern std::unique_ptr<GIFPlayer> PLAYER_RIGHT_TEXTURE;
extern std::unique_ptr<GIFPlayer> PLAYER_BACK_TEXTURE;


