#include <allegro5/allegro.h>
#include "thank_you.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "menu_scene.h"
#include "animation_a.h"
#include "animation_b.h"

static Button backButton;
int score;

static void init(void) {
    backButton = button_create(SCREEN_W / 2 - 200, 650, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    FILE* f = fopen("Assets/leaderboard.txt", "r+");

    const char* audio_path = "Assets/audio/evil.mp3";
    evilSound = al_load_sample(audio_path);
    if (!evilSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }
    const char* audio_path2 = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path2);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path2);
    }
    al_play_sample(evilSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
}

static void update(void) {
    update_button(&backButton);
    if (mouseState.buttons && backButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_animation_b());
    }
}

static void draw(void) {
    // Draw "Thank You" text
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(255, 255, 255),
        SCREEN_W / 2,
        300, // Adjust the vertical position as needed
        ALLEGRO_ALIGN_CENTER,
        "To be continued"
    );

    // Draw back button
    draw_button(backButton);

    // Back button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        650 + 28 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "BACK"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        650 + 31 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "BACK"
    );
}

static void destroy(void) {
    destroy_button(&backButton);
}

Scene create_thank_you_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "monologue";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
