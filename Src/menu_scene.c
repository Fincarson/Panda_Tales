#include <allegro5/allegro.h>
#include <string.h>
#include "menu_scene.h"
#include "game_scene.h"
#include "setting_scene.h"
#include "loading_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"

static Button settingButton;
static Button playButton;
static Button exitButton;

ALLEGRO_BITMAP* backgroundPic;

int maxHealth;
int weaponDamage;
int damageResistance;
int bulletSpeed;
int validBoss;
int validBossDead;
int currentFireRate;

int sound;

static void init(void) {
    playButton = button_create(SCREEN_W / 2 - 200, 550, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    settingButton = button_create(SCREEN_W / 2 - 200, 700, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    exitButton = button_create(SCREEN_W / 2 - 200, 850, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    sound = 0;

    const char* audio_path = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    backgroundPic = al_load_bitmap("Assets/menu_background.png");
    change_bgm("Assets/audio/LobbyForest.mp3");

    maxHealth = 50;
    weaponDamage = 10;
    damageResistance = 0;
    bulletSpeed = 1;
    LEVEL = 1;
    validBoss = 0;
    validBossDead = 0;
    currentFireRate = 1;
    score = 0;
    weaponEquip = 1;
    sniperOwned = 0;
}

static void update(void) {
    update_button(&playButton);
    update_button(&settingButton);
    update_button(&exitButton);
    if (keyState[ALLEGRO_KEY_ENTER]) {
        change_scene(create_loading_scene());
    }

    /*
        [TODO HACKATHON 4-3] 
        
        Change scene to setting scene when the button is pressed
    */
    if (mouseState.buttons&& playButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_loading_scene());
    }
    if (mouseState.buttons&& settingButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_setting_scene());
    }
    if (mouseState.buttons && exitButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        exit(1);
    }
}

static void draw(void) {
    al_init_image_addon();
    int blur_scale_factor = 15; // Factor for blurring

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

    // Title Text
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(146, 161, 185),
        SCREEN_W / 2,
        295,
        ALLEGRO_ALIGN_CENTER,
        "PANDA TALES"
    );
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(199, 207, 221),
        SCREEN_W / 2,
        295,
        ALLEGRO_ALIGN_CENTER,
        "PANDA TALES"
    );

    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255),
        SCREEN_W / 2,
        500,
        ALLEGRO_ALIGN_CENTER,
        ""
    );

    // button
    draw_button(playButton);
    // button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        550 + 28 + playButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "PLAY"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        550 + 31 + playButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "PLAY"
    );

    draw_button(settingButton);
    // button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        700 + 28 + settingButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "SETTING"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        700 + 31 + settingButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "SETTING"
    );

    draw_button(exitButton);
    // button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        850 + 28 + exitButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "EXIT"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        850 + 31 + exitButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "EXIT"
    );


    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        300,
        1030,
        ALLEGRO_ALIGN_CENTER,
        "version 0.0.0 - alpha.01 - Vincent"
    );
}

static void destroy(void) {
    destroy_button(&settingButton);
}


Scene create_menu_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "menu";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
