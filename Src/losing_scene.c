#include <allegro5/allegro.h>
#include "losing_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "loading_scene.h"
#include "monologue.h"

int LEVEL;

static Button backButton;
static Button retryButton;
ALLEGRO_BITMAP* losingPic;
ALLEGRO_BITMAP* backgroundPic;

static void init(void) {
    backButton = button_create(SCREEN_W / 2 - 500, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    retryButton = button_create(SCREEN_W / 2 + 100, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    losingPic = al_load_bitmap("Assets/panda_lose.png");
    change_bgm("Assets/audio/gameOver.mp3");
    backgroundPic = al_load_bitmap("Assets/Lost.jpg");
}

static void update(void) {

    update_button(&backButton);
    update_button(&retryButton);

    if (mouseState.buttons && backButton.hovered == true &&  LEVEL == 4) {
        change_scene(create_monologue_scene());
    }
    if (mouseState.buttons && backButton.hovered == true && LEVEL != 4) {
        change_scene(create_menu_scene());
    }
    if (mouseState.buttons && retryButton.hovered == true && LEVEL != 4) {
        change_scene(create_loading_scene());
    }

}

static void draw(void) {
    al_init_image_addon();
    int blur_scale_factor = 1; // Factor for blurring

    // Create a temporary bitmap for the blur effect
    ALLEGRO_BITMAP* temp_bitmap = al_create_bitmap(
        al_get_bitmap_width(backgroundPic) / blur_scale_factor,
        al_get_bitmap_height(backgroundPic) / blur_scale_factor
    );

    ALLEGRO_BITMAP* old_target = al_get_target_bitmap();
    al_set_target_bitmap(temp_bitmap);
    al_draw_scaled_bitmap(
        backgroundPic,
        0, 0,
        al_get_bitmap_width(backgroundPic), al_get_bitmap_height(backgroundPic),
        0, 0,
        al_get_bitmap_width(temp_bitmap), al_get_bitmap_height(temp_bitmap),
        0
    );

    // Scale back to full screen size
    al_set_target_bitmap(old_target);
    al_draw_scaled_bitmap(
        temp_bitmap,
        0, 0,
        al_get_bitmap_width(temp_bitmap), al_get_bitmap_height(temp_bitmap),
        0, 0,
        SCREEN_W, SCREEN_H,
        0
    );

    al_destroy_bitmap(temp_bitmap); // Clean up temporary bitmap

    // Darken the background with a semi-transparent overlay
    al_draw_filled_rectangle(
        0, 0, SCREEN_W, SCREEN_H,
        al_map_rgba(0, 0, 0, 128) // Semi-transparent black
    );



    al_draw_tinted_scaled_bitmap(
        losingPic,
        al_map_rgb(255, 255, 255), // Tint color
        0, 0,                      // Source X, Y
        64, 64,                    // Source width, height
        SCREEN_W / 2 - 250,        // Destination X
        SCREEN_H / 2 - 200,        // Destination Y
        500, 500,                  // Destination width, height
        0                          // Flags
    );

    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        250,
        ALLEGRO_ALIGN_CENTER,
        "GAME OVER"
    );


    // button
    draw_button(backButton);
    draw_button(retryButton);
    //button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2 - 300,
        950 + 28 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "MAIN MENU"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2 - 300,
        950 + 31 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "MAIN MENU"
    );

    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2 + 300,
        950 + 28 + retryButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "RETRY"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2 + 300,
        950 + 31 + retryButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "RETRY"
    );    
}

static void destroy(void) {
    destroy_button(&backButton);
}

Scene create_losing_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
