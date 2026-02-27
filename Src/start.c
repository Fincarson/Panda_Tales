#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "setting_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "leaderboard.h"
#include "animation_b.h"
#include "thank_you.h"
#include "animation_a.h"

#define FADE_SPEED 0.02f // Speed of fade-in and fade-out

ALLEGRO_BITMAP* APic;
ALLEGRO_BITMAP* BPic;
ALLEGRO_BITMAP* CPic;
ALLEGRO_BITMAP* gamer;
ALLEGRO_BITMAP* gamerMad;
ALLEGRO_BITMAP* CodeAPic;
ALLEGRO_BITMAP* CodeBPic;
ALLEGRO_BITMAP* CodeCPic;
ALLEGRO_BITMAP* ERROR;
ALLEGRO_BITMAP* computer;
ALLEGRO_FONT* font;
ALLEGRO_SAMPLE_INSTANCE* BGM_INSTANCE;
ALLEGRO_SAMPLE* BGM;

static Button startButton;

static void init(void) {
    change_bgm("None");
    startButton = button_create(SCREEN_W / 2 - 200, SCREEN_H/2 - 90, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
}

static void update(void) {
     update_button(&startButton);
     if (mouseState.buttons && startButton.hovered == true) {
         al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
         change_scene(create_animation_a());
     }
}

static void draw(void) {
    draw_button(startButton);
    // button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        450 + 28 + startButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "START"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        450 + 31 + startButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "START"
    );
}

static void destroy(void) {
    al_destroy_bitmap(APic);
    al_destroy_bitmap(BPic);
    al_destroy_bitmap(CPic);
    al_destroy_font(font);
}

Scene create_start(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
