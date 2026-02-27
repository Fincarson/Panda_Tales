#include <allegro5/allegro.h>
#include "winning_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "shop.h"
#include "loading_shop_scene.h"

static Button continueButton;
ALLEGRO_BITMAP* winningPic;
ALLEGRO_BITMAP* backgroundPic;

static void init(void) {
    const char* audio_path = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    const char* audio_path2 = "Assets/audio/victory.mp3";
    victorySound = al_load_sample(audio_path2);
    if (!victorySound) {
        game_abort("Failed to load Audio %s", audio_path2);
    }
    continueButton = button_create(SCREEN_W / 2 - 200, 850, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    winningPic = al_load_bitmap("Assets/panda_win.png");
    change_bgm("None");
    backgroundPic = al_load_bitmap("Assets/winner.png");

    al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);
    al_play_sample(victorySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
}

int timer = 150;
static void update(void) {
    timer--;
    update_button(&continueButton);

    if (mouseState.buttons && continueButton.hovered == true && timer <= 0) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_loading_shop_scene());
    }

}

static void draw(void) {
    al_init_image_addon();
    int blur_scale_factor = 1; // Factor for blurring


    // Draw the panda winning image with transparency
    al_draw_tinted_scaled_bitmap(
        winningPic,
        al_map_rgb(255, 255, 255), // No tint
        0, 0,                      // Source dimensions
        al_get_bitmap_width(winningPic), al_get_bitmap_height(winningPic), // Full size of the image
        SCREEN_W / 2 - 250,        // Destination X
        SCREEN_H / 2 - 250,        // Destination Y
        500, 500,                  // Scaled dimensions
        0                          // Flags
    );

    // button
    draw_button(continueButton);
    //button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        850 + 28 + continueButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "CONTINUE"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        850 + 31 + continueButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "CONTINUE"
    );
}

static void destroy(void) {
    destroy_button(&continueButton);
}

Scene create_winning_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
