#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "setting_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "leaderboard.h"
#include "animation_a.h"

#define FADE_SPEED 0.02f // Speed of fade-in and fade-out

ALLEGRO_BITMAP* APic;
ALLEGRO_BITMAP* BPic;
ALLEGRO_BITMAP* CPic;
ALLEGRO_BITMAP* gamer;
ALLEGRO_BITMAP* CodeAPic;
ALLEGRO_BITMAP* CodeBPic;
ALLEGRO_FONT* font;
ALLEGRO_SAMPLE_INSTANCE* BGM_INSTANCE;
ALLEGRO_SAMPLE* BGM;

static void init(void) {
    change_bgm("Assets/audio/gameStart.mp3");

    gamer = al_load_bitmap("Assets/gamer.jpg");
    APic = al_load_bitmap("Assets/pica.png");
    BPic = al_load_bitmap("Assets/picb.png");
    CPic = al_load_bitmap("Assets/picc.png");
    CodeAPic = al_load_bitmap("Assets/CodeA.png");
    CodeBPic = al_load_bitmap("Assets/CodeB.png");

    const char* audio_path = "Assets/audio/legobrick.mp3";
    legoBrick = al_load_sample(audio_path);
    if (!legoBrick) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    const char* audio_pathA = "Assets/audio/OK.mp3";
    speechA = al_load_sample(audio_pathA);
    if (!speechA) {
        game_abort("Failed to load Audio %s", audio_pathA);
    }

    const char* audio_pathB = "Assets/audio/MAKEGAME.mp3";
    speechB = al_load_sample(audio_pathB);
    if (!speechB) {
        game_abort("Failed to load Audio %s", audio_pathB);
    }

    const char* audio_pathC = "Assets/audio/wonderful.mp3";
    speechC = al_load_sample(audio_pathC);
    if (!speechC) {
        game_abort("Failed to load Audio %s", audio_pathC);
    }

    // Use Allegro's built-in font
    font = al_create_builtin_font();

    float opacity = 0.0f; // Start fully transparent
    const char* text = "Somewhere in Taiwan";

    // Calculate text position for perfect centering
    int text_x = SCREEN_W / 2;
    int text_y = SCREEN_H / 2 - 10; // Centered in the middle

    // **Fade-in effect**
    for (; opacity < 1.0f; opacity += FADE_SPEED) {
        al_clear_to_color(al_map_rgb(0, 0, 0));
        al_draw_text(TITLE_FONT, al_map_rgba_f(opacity, opacity, opacity, opacity), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
        al_flip_display();
        al_rest(0.02);
    }

    // **Keep text fully visible for 5 seconds**
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_rest(3.0);

    // **Fade-out effect**
    for (; opacity > 0.0f; opacity -= FADE_SPEED) {
        al_clear_to_color(al_map_rgb(0, 0, 0));
        al_draw_text(TITLE_FONT, al_map_rgba_f(opacity, opacity, opacity, opacity), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
        al_flip_display();
        al_rest(0.02);
    }

    text_x = SCREEN_W / 2;
    text_y = SCREEN_H / 2 + 400;
    text = "Ok";

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CodeAPic, 0, 0, 0);
    al_flip_display();
    al_rest(1.0);
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_play_sample(speechA, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_rest(2.0);

    int img_width = al_get_bitmap_width(gamer);
    int img_height = al_get_bitmap_height(gamer);

    text = "Let's make the game.";
    // **Show the first image**
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(
        gamer,               // The bitmap to draw
        0, 0,                // Source position (top-left of the image)
        img_width, img_height, // Source width and height (original image size)
        0, 0,                // Destination position (top-left corner of the screen)
        SCREEN_W, SCREEN_H,  // Destination width and height (full screen)
        0                    // Flags (0 for default behavior)
    );

    al_flip_display();
    al_flip_display();
    al_rest(0.5);
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_play_sample(speechB, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_rest(2.0);

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(BPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    al_play_sample(legoBrick, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(BPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    al_play_sample(legoBrick, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(BPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    al_play_sample(legoBrick, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CPic, 0, 0, 0);
    al_flip_display();
    al_rest(0.5);

    // **Show the first image**
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(APic, 0, 0, 0);
    al_flip_display();
    al_rest(1.0); // Wait for 1 second

    text = "Wonderful";
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CodeBPic, 0, 0, 0);
    al_flip_display();
    al_rest(1.0);
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_play_sample(speechC, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_rest(2.0);

    // **Change scene after displaying all images**
    change_scene(create_menu_scene());
}

static void update(void) {
    // Nothing needed here since we handle everything in init()
}

static void draw(void) {
    // Nothing needed since everything is drawn sequentially in init()
}

static void destroy(void) {
    al_destroy_bitmap(APic);
    al_destroy_bitmap(BPic);
    al_destroy_bitmap(CPic);
    al_destroy_font(font);
}

Scene create_animation_a(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
