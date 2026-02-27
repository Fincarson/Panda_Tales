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

static Button exitButton;

static void init(void) {
    change_bgm("None");

    gamer = al_load_bitmap("Assets/gamer.jpg");
    gamerMad = al_load_bitmap("Assets/gamermad.jpg");
    APic = al_load_bitmap("Assets/pica.png");
    BPic = al_load_bitmap("Assets/picb.png");
    CPic = al_load_bitmap("Assets/picc.png");
    CodeAPic = al_load_bitmap("Assets/CodeA.png");
    CodeBPic = al_load_bitmap("Assets/CodeB.png");
    CodeCPic = al_load_bitmap("Assets/CodeC.png");
    ERROR = al_load_bitmap("Assets/ERROR.png");
    computer = al_load_bitmap("Assets/computer.jpg");

    const char* audio_path = "Assets/audio/legobrick.mp3";
    legoBrick = al_load_sample(audio_path);
    if (!legoBrick) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    const char* audio_pathA = "Assets/audio/MISSING.mp3";
    speechA = al_load_sample(audio_pathA);
    if (!speechA) {
        game_abort("Failed to load Audio %s", audio_pathA);
    }

    const char* audio_pathB = "Assets/audio/ADD.mp3";
    speechB = al_load_sample(audio_pathB);
    if (!speechB) {
        game_abort("Failed to load Audio %s", audio_pathB);
    }

    const char* audio_pathC = "Assets/audio/WHAT.mp3";
    speechC = al_load_sample(audio_pathC);
    if (!speechC) {
        game_abort("Failed to load Audio %s", audio_pathC);
    }

    const char* audio_pathD = "Assets/audio/eror.mp3";
    ErrorWindow = al_load_sample(audio_pathD);
    if (!ErrorWindow) {
        game_abort("Failed to load Audio %s", audio_pathD);
    }

    const char* audio_pathE = "Assets/audio/crow.mp3";
    crow = al_load_sample(audio_pathE);
    if (!crow) {
        game_abort("Failed to load Audio %s", audio_pathE);
    }

    // Use Allegro's built-in font
    font = al_create_builtin_font();

    float opacity = 0.0f; // Start fully transparent
    const char* text = "Somewhere in Taiwan";

    // Calculate text position for perfect centering
    int text_x = SCREEN_W / 2;
    int text_y = SCREEN_H / 2 - 10; // Centered in the middle

    text_x = SCREEN_W / 2;
    text_y = SCREEN_H / 2 + 400;
    text = "Hmm, something is still missing";

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(CodeCPic, 0, 0, 0);
    al_flip_display();
    al_rest(1.0);
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_play_sample(speechA, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_rest(4.0);

    int img_width = al_get_bitmap_width(gamer);
    int img_height = al_get_bitmap_height(gamer);
    text = "Let's add more";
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

    text = "What?";
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(ERROR, 0, 0, 0);
    al_flip_display();
    al_rest(1.0);
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_play_sample(speechC, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_rest(2.0);

    text_x = SCREEN_W / 2;
    text_y = SCREEN_H / 2;
    text = ":(    Your coding skill sucks";
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_play_sample(ErrorWindow, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    al_clear_to_color(al_map_rgb(135, 206, 250));
    al_draw_text(TITLE_FONT, al_map_rgb(255, 255, 255), text_x, text_y, ALLEGRO_ALIGN_CENTER, text);
    al_flip_display();
    al_rest(3.0);

    al_clear_to_color(al_map_rgb(0, 0, 0));

    img_width = al_get_bitmap_width(gamerMad);
    img_height = al_get_bitmap_height(gamerMad);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(
        gamerMad,               // The bitmap to draw
        0, 0,                // Source position (top-left of the image)
        img_width, img_height, // Source width and height (original image size)
        0, 0,                // Destination position (top-left corner of the screen)
        SCREEN_W, SCREEN_H,  // Destination width and height (full screen)
        0                    // Flags (0 for default behavior)
    );
    al_flip_display();
    al_rest(2.0);

    img_width = al_get_bitmap_width(computer);
    img_height = al_get_bitmap_height(computer);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(
        computer,               // The bitmap to draw
        0, 0,                // Source position (top-left of the image)
        img_width, img_height, // Source width and height (original image size)
        0, 0,                // Destination position (top-left corner of the screen)
        SCREEN_W, SCREEN_H,  // Destination width and height (full screen)
        0                    // Flags (0 for default behavior)
    );
    al_flip_display();
    al_play_sample(crow, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    exitButton = button_create(SCREEN_W / 2 - 200, 850, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    
}

static void update(void) {
     update_button(&exitButton);
     if (mouseState.buttons && exitButton.hovered == true) {
         al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
         exit(1);
     }
}

static void draw(void) {
    int img_width = al_get_bitmap_width(computer);
    int img_height = al_get_bitmap_height(computer);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(
        computer,               // The bitmap to draw
        0, 0,                // Source position (top-left of the image)
        img_width, img_height, // Source width and height (original image size)
        0, 0,                // Destination position (top-left corner of the screen)
        SCREEN_W, SCREEN_H,  // Destination width and height (full screen)
        0                    // Flags (0 for default behavior)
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
}

static void destroy(void) {
    al_destroy_bitmap(APic);
    al_destroy_bitmap(BPic);
    al_destroy_bitmap(CPic);
    al_destroy_font(font);
}

Scene create_animation_b(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
