#include "Common.hpp"


void setback() {

	Scene::Resize(WIDTH, HEIGHT);
	Window::Resize(WIDTH, HEIGHT);
	Scene::SetBackground(Palette::White);
	Window::SetTitle(TITLE);
}



GIFTexture::GIFTexture(Array<Texture> t,Array<int32> i):textures(t),delays(i){}

const Array<Texture>& GIFTexture::get_textures() const {
	return textures;
}

const Array<int32>& GIFTexture::get_delays() const {
	return delays;
}


void GIFTexture::draw(Vec2 pos,double scale) const {
	const double t = Scene::Time();
	const size_t frameIndex = AnimatedGIFReader::GetFrameIndex(t, delays);
	textures[frameIndex].scaled(scale).drawAt(pos);
}


void GIFTexture::draw(Point pos, double scale) const{
	const double t = Scene::Time();
	const size_t frameIndex = AnimatedGIFReader::GetFrameIndex(t, delays);
	textures[frameIndex].scaled(scale).draw(pos);
}



GIFTexture gif_to_texture(String path, double hue_shift) {
	AnimatedGIFReader gif{ path };
	Array<Image> images;
	Array<Texture> textures;
	Array<int32> delays;
	gif.read(images, delays);
	if(hue_shift) {
		for (auto&& image : images) {
			for (auto& pixel : image) {
				if (pixel.a == 0) {
					continue;
				}
				HSV hsv{ pixel };
				if (hsv.s > 0.1) {
					hsv.h = Math::Fmod(hsv.h + hue_shift, 360.0);
					if (hsv.h < 0.0) hsv.h += 360.0;
					pixel = hsv.toColor(pixel.a);
				}
			}
		}
	}
	textures = images.map([](const Image& image) { return Texture{ image }; });
	images.clear();
	return GIFTexture{ textures,delays };
}

std::unique_ptr<Font> FONT;
std::unique_ptr<Font> FONT_BOLD;
std::unique_ptr<Texture> LIGHT_TEXTURE;
std::unique_ptr<Texture> PLUS_POWER_TEXTURE;
std::unique_ptr<Texture> UP_HP_TEXTURE;
std::unique_ptr<Texture> RICE_BALL_TEXTURE;
std::unique_ptr<Texture> WATCH_TEXTURE;
std::unique_ptr<Texture> TORCH_TEXTURE;
std::unique_ptr<Texture> TREE_TEXTURE;
std::unique_ptr<Texture> FIRE_CHARGE_TEXTURE;
std::unique_ptr<Texture> SWORD_TEXTURE;
std::unique_ptr<Texture> ROCK_TEXTURE;
std::unique_ptr<Texture> ROCK_BROKEN_TEXTURE;
std::unique_ptr<Texture> GROUND_TEXTURE;
std::unique_ptr<Texture> ARROW_TEXTURE;
std::unique_ptr<Texture> PATH_TEXTURE;
std::unique_ptr<Texture> TILE_TEXTURE;
std::unique_ptr<Texture> LAST_PATH_TEXTURE;
std::unique_ptr<Texture> BRICK_TEXTURE;
std::unique_ptr<Texture> SEALING_BLUE_TEXTURE;
std::unique_ptr<Texture> SEALING_RED_TEXTURE;
std::unique_ptr<Texture> CURTAIN_BOTTOM_TEXTURE;
std::unique_ptr<Texture> CURTAIN_TEXTURE;
std::unique_ptr<GIFTexture> COIN_GIF;
std::unique_ptr<GIFTexture> DIAMOND_GIF;
std::unique_ptr<GIFTexture> GOLD_GIF;
std::unique_ptr<GIFTexture> PRESENT_GIF;
std::unique_ptr<GIFTexture> TORCH_GIF;
std::unique_ptr<GIFTexture> FLAME_GIF;
std::unique_ptr<GIFTexture> SLIME_RED_GIF;
std::unique_ptr<GIFTexture> SLIME_ORANGE_GIF;
std::unique_ptr<GIFTexture> SLIME_YELLOW_GIF;
std::unique_ptr<GIFTexture> SLIME_GREEN_GIF;
std::unique_ptr<GIFTexture> SLIME_CYAN_GIF;
std::unique_ptr<GIFTexture> SLIME_BLUE_GIF;
std::unique_ptr<GIFTexture> SLIME_PURPLE_GIF;
std::unique_ptr<GIFTexture> PLAYER_FRONT_GIF;
std::unique_ptr<GIFTexture> PLAYER_LEFT_GIF;
std::unique_ptr<GIFTexture> PLAYER_RIGHT_GIF;
std::unique_ptr<GIFTexture> PLAYER_BACK_GIF;

GIFPlayer::GIFPlayer(GIFTexture& g):gif(&g){

}

void GIFPlayer::set_gif(GIFTexture& g) {
	gif = &g;
}

void GIFPlayer::update() {
	time += Scene::DeltaTime();
}

void GIFPlayer::draw(Vec2 pos,double scale){
	if (not gif) {
		return;
	}
	const ScopedRenderStates2D sampler{ SamplerState::ClampNearest };
	const size_t index = AnimatedGIFReader::GetFrameIndex(time, gif->get_delays());
	gif->get_textures()[index].scaled(scale).draw(pos);
}

void GIFPlayer::drawAt(Vec2 pos, double scale) {
	if (not gif) {
		return;
	}
	const ScopedRenderStates2D sampler{ SamplerState::ClampNearest };
	const size_t index = AnimatedGIFReader::GetFrameIndex(time, gif->get_delays());
	gif->get_textures()[index].scaled(scale).drawAt(pos);
}

std::unique_ptr<GIFPlayer> ANIMATED_TORCH_TEXTURE;
std::unique_ptr<GIFPlayer> COIN_TEXTURE;
std::unique_ptr<GIFPlayer> DIAMOND_TEXTURE;
std::unique_ptr<GIFPlayer> GOLD_TEXTURE;
std::unique_ptr<GIFPlayer> PRESENT_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_RED_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_ORANGE_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_YELLOW_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_GREEN_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_CYAN_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_BLUE_TEXTURE;
std::unique_ptr<GIFPlayer> SLIME_PURPLE_TEXTURE;
std::unique_ptr<GIFPlayer> PLAYER_FRONT_TEXTURE;
std::unique_ptr<GIFPlayer> PLAYER_LEFT_TEXTURE;
std::unique_ptr<GIFPlayer> PLAYER_BACK_TEXTURE;
std::unique_ptr<GIFPlayer> PLAYER_RIGHT_TEXTURE;
