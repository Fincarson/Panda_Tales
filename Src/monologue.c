#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "monologue.h"
#include "game.h"
#include "loading_scene.h"

int LEVEL;

// State variables
static float opacity = 0.0f;  // Text opacity
static int state = 0;         // 0: fade-in "No...", 1: visible "No...", 2: fade-out "No...",
// 3: fade-in "Wake up!", 4: visible "Wake up!", 5: fade-out "Wake up!", 6: waiting for transition
static int timer = 0;         // Timer to control transitions

// Timing and fade parameters
#define FADE_SPEED 0.02f      // Speed of fade-in and fade-out
#define VISIBLE_TIME 240      // Time for the text to stay fully visible (e.g., 4 seconds at 60 FPS)
#define WAIT_TIME 120         // Time to wait before transitioning after fade-out (e.g., 2 seconds at 60 FPS)

// Text variables
static const char* first_text = "No...";
static const char* second_text = "I say when we're done!";

static void init(void) {
    opacity = 0.0f;    // Reset opacity
    state = 0;         // Start with fade-in for the first text
    timer = 0;         // Reset timer

    change_bgm("None");

    const char* audio_path = "Assets/audio/no.mp3";
    nah = al_load_sample(audio_path);
    if (!nah) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    const char* audio_path2 = "Assets/audio/say.mp3";
    say = al_load_sample(audio_path2);
    if (!say) {
        game_abort("Failed to load Audio %s", audio_path2);
    }
}

int valid = 1;
int validA = 1;
static void update(void) {
    switch (state) {
    case 0: // Fade-in "No..."
        opacity += FADE_SPEED;
        if (opacity >= 1.0f) { // Fully visible
            opacity = 1.0f;
            state = 1; // Move to visible state for "No..."
            timer = 0; // Reset timer
        }
        if (valid) {
            valid = 0;
            al_play_sample(nah, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        }
        break;

    case 1: // Fully visible "No..."
        timer++;
        if (timer >= VISIBLE_TIME) {
            state = 2; // Move to fade-out for "No..."
        }
        break;

    case 2: // Fade-out "No..."
        opacity -= FADE_SPEED;
        if (opacity <= 0.0f) { // Fully invisible
            opacity = 0.0f;
            state = 3; // Move to fade-in for "Wake up!"
            timer = 0; // Reset timer
        }
        break;

    case 3: // Fade-in "Wake up!"
        opacity += FADE_SPEED;
        if (opacity >= 1.0f) { // Fully visible
            opacity = 1.0f;
            state = 4; // Move to visible state for "Wake up!"
            timer = 0; // Reset timer
        }
        if (validA) {
            validA = 0;
            al_play_sample(say, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        }
        break;

    case 4: // Fully visible "Wake up!"
        timer++;
        if (timer >= VISIBLE_TIME) {
            state = 5; // Move to fade-out for "Wake up!"
        }
        break;

    case 5: // Fade-out "Wake up!"
        opacity -= FADE_SPEED;
        if (opacity <= 0.0f) { // Fully invisible
            opacity = 0.0f;
            state = 6; // Move to waiting state
            timer = 0; // Reset timer
        }
        break;

    case 6: // Waiting before transitioning
        timer++;
        if (timer >= WAIT_TIME) {
            LEVEL++;
            change_scene(create_loading_scene()); // Transition to the next scene
        }
        break;
    }
}

static void draw(void) {
    // Determine which text to display based on the state
    const char* text_to_draw = (state <= 2) ? first_text : second_text;

    // Draw the text with the current opacity
    ALLEGRO_COLOR color = al_map_rgba_f(opacity, opacity, opacity, opacity);
    al_draw_text(
        P1_FONT,
        color,
        SCREEN_W / 2, SCREEN_H / 2,
        ALLEGRO_ALIGN_CENTER,
        text_to_draw
    );
}

static void destroy(void) {
    // Nothing specific to destroy for now
}

Scene create_monologue_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "monologue";
    scene.init = &init;
    scene.update = &update;
    scene.draw = &draw;
    scene.destroy = &destroy;

    return scene;
}
