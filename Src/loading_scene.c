#include <allegro5/allegro.h>
#include <string.h>
#include "menu_scene.h"
#include "loading_scene.h"
#include "game_scene.h"
#include "setting_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"

static int timer_countdown;
static ALLEGRO_BITMAP* player_bitmap;

ALLEGRO_BITMAP* backgroundPic;

static void init(void) {
    timer_countdown = 120;

    if (LEVEL == 1) {
        backgroundPic = al_load_bitmap("Assets/loading_dungeon.png");
        change_bgm("Assets/audio/PortalDungeon.mp3");
    }
    else if (LEVEL == 2) {
        backgroundPic = al_load_bitmap("Assets/loading_horror.jpg");
        change_bgm("NONE");
    }
    else if (LEVEL == 3) {
        backgroundPic = al_load_bitmap("Assets/scary.jpg");
        change_bgm("Assets/audio/boss_verA.mp3");
    }
    else if (LEVEL == 4) {
        backgroundPic = al_load_bitmap("Assets/pandavs.jpg");
    }
    else if (LEVEL == 5) {
        backgroundPic = al_load_bitmap("Assets/Lost.jpg");
        change_bgm("Assets/audio/boss_verB.mp3");
    }
    else if (LEVEL == 6) {
        backgroundPic = al_load_bitmap("Assets/burning_castle.jpg");
        change_bgm("Assets/audio/boss_verC.mp3");
    }

     player_bitmap = al_load_bitmap("Assets/panda2.png");
     if (!player_bitmap) {
         game_abort("Failed to load player bitmap");
    }
}

static void update(void) {
    timer_countdown--;
    if (timer_countdown == 0) {
        change_scene(create_game_scene());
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

    if (LEVEL == 1) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(146, 161, 185),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "THE DUNGEON"
        );
    }
    else if (LEVEL == 2) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(146, 161, 185),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "Where...am I?"
        );
    }
    else if (LEVEL == 3) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(146, 161, 185),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "Is that...me?"
        );
    }
    else if (LEVEL == 4) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(146, 161, 185),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "Phase 2"
        );
    }
    else if (LEVEL == 5) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(146, 161, 185),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "I am...alive?"

        );
    }
    else if (LEVEL == 6) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(255, 0, 0),
            SCREEN_W / 2 + 40,
            SCREEN_H / 2,
            ALLEGRO_ALIGN_CENTER,
            "Ready?"
        );
    }
    

    al_draw_scaled_bitmap(player_bitmap,
        0, 0, 32, 32,
        SCREEN_W / 4, SCREEN_H / 2, 64, 64, 0);
}

static void destroy(void) {
    al_destroy_bitmap(player_bitmap);
}


Scene create_loading_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "loading";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
