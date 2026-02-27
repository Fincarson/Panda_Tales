#include <allegro5/allegro.h>
#include "losing_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "loading_scene.h"
#include "game.h"
#include "thank_you.h"
#include "setting_scene.h"

#define MAX_LDB 100

static Button backButton;
ALLEGRO_BITMAP* backgroundPic;
ALLEGRO_BITMAP* backgroundPic2;

char names[MAX_LDB][20];
int scores[MAX_LDB];
int size;

int score;
int name_len;
char player_name[69];

static void init(void) {
    backButton = button_create(SCREEN_W / 2 - 200, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    backgroundPic = al_load_bitmap("Assets/wall.jpg");

    const char* audio_path = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    FILE* f = fopen("Assets/leaderboard.txt", "r");

    fscanf_s(f, "%d", &size);
    game_log("%d", size);
    for (int i = 0; i < size; i++) {
        fscanf_s(f, "%s %d", names[i], 20, &scores[i]);
    }

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;

                char tempC[20];
                strcpy_s(tempC, 20, names[j]);
                strcpy_s(names[j], 20, names[j + 1]);
                strcpy_s(names[j + 1], 20, tempC);

            }
        }
    }

}

static void update(void) {
    update_button(&backButton);

    if (mouseState.buttons && backButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_menu_scene());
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
        al_map_rgba(0, 0, 0, 150) // Semi-transparent black
    );

    al_draw_text(
        TITLE_FONT,
        al_map_rgb(146, 161, 185),
        SCREEN_W / 2,
        85,
        ALLEGRO_ALIGN_CENTER,
        "LEADERBOARD"
    );
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(199, 207, 221),
        SCREEN_W / 2,
        80,
        ALLEGRO_ALIGN_CENTER,
        "LEADERBOARD"
    );

    // Center the leaderboard content
    int numX = SCREEN_W / 2 - 300;  // Adjust X position for numbers
    int nameX = SCREEN_W / 2 - 150; // Adjust X position for player names
    int scoreX = SCREEN_W / 2 + 150; // Adjust X position for scores

    int endPoint = (size < 10) ? size : 10; // Limit display to top 10
    for (int i = 0; i < endPoint; i++) {
        char numbers[20];
        snprintf(numbers, 20, "%d", i + 1);
        al_draw_text(P2_FONT,
            al_map_rgb(255, 255, 255),
            numX, 200 + (i * 50), // Centered for number column
            ALLEGRO_ALIGN_CENTER,
            numbers);

        al_draw_text(P2_FONT,
            al_map_rgb(255, 255, 255),
            nameX, 200 + (i * 50), // Centered for name column
            ALLEGRO_ALIGN_CENTER,
            names[i]);

        char scoreschar[20];
        snprintf(scoreschar, 20, "%d", scores[i]);
        al_draw_text(P2_FONT,
            al_map_rgb(255, 255, 255),
            scoreX, 200 + (i * 50), // Centered for score column
            ALLEGRO_ALIGN_CENTER,
            scoreschar);
    }

    // Draw button
    draw_button(backButton);

    // Button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        950 + 28 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "BACK"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        950 + 31 + backButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "BACK"
    );
}
static void destroy(void) {
    destroy_button(&backButton);


}

Scene create_leaderboard_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "losing";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}

Button submitButton;

static void submit_init(void) {
    submitButton = button_create(SCREEN_W / 2 - 200, 800, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    backgroundPic2 = al_load_bitmap("Assets/death_note.jpg");

    //change_bgm("Assets/audio/menu_bgm.mp3");
}

static void submit_update(void) {
    update_button(&submitButton);

    if (mouseState.buttons && submitButton.hovered == true && name_len != 0) {
        // Open the leaderboard file in read/write mode
        FILE* f = fopen("Assets/leaderboard.txt", "r+");
        if (!f) {
            game_abort("Failed to open leaderboard file!");
        }

        // Read the current leaderboard data
        fscanf_s(f, "%d", &size);
        for (int i = 0; i < size; i++) {
            fscanf_s(f, "%s %d", names[i], 20, &scores[i]);
        }

        // Add the new entry
        if (size < MAX_LDB) {
            strcpy_s(names[size], 20, player_name);
            scores[size] = score;
            size++;
        }

        // Sort the leaderboard
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (scores[j] < scores[j + 1]) {
                    int temp = scores[j];
                    scores[j] = scores[j + 1];
                    scores[j + 1] = temp;

                    char tempC[20];
                    strcpy_s(tempC, 20, names[j]);
                    strcpy_s(names[j], 20, names[j + 1]);
                    strcpy_s(names[j + 1], 20, tempC);
                }
            }
        }

        // Rewrite the sorted leaderboard back to the file
        rewind(f);
        fprintf(f, "%d\n", size);
        for (int i = 0; i < size; i++) {
            fprintf(f, "%s %d\n", names[i], scores[i]);
        }

        fclose(f);
        change_scene(create_thank_you_scene());
    }

    // Handle backspace for removing characters from the name input
    if (keyState[ALLEGRO_KEY_BACKSPACE] && name_len > 0) {
        player_name[name_len - 1] = '\0';
        name_len--;
        al_rest(0.2);
    }

    // Handle input for entering the player's name
    for (int i = ALLEGRO_KEY_A; i <= ALLEGRO_KEY_Z; i++) {
        if (keyState[i] && name_len < 10) {
            player_name[name_len++] = i - ALLEGRO_KEY_A + 'A';
            player_name[name_len] = '\0'; // Null-terminate the string
            al_rest(0.2);
        }
    }
}

static void submit_draw(void) {
    al_init_image_addon();
    int blur_scale_factor = 1; // Factor for blurring

    // Create a temporary bitmap for the blur effect
    ALLEGRO_BITMAP* temp_bitmap = al_create_bitmap(
        al_get_bitmap_width(backgroundPic2),
        al_get_bitmap_height(backgroundPic2)
    );

    ALLEGRO_BITMAP* old_target = al_get_target_bitmap();
    al_set_target_bitmap(temp_bitmap);
    al_draw_scaled_bitmap(
        backgroundPic2,
        0, 0,
        al_get_bitmap_width(backgroundPic2), al_get_bitmap_height(backgroundPic2),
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

    al_destroy_bitmap(temp_bitmap); // Clean up temporary 

    al_draw_text(P2_FONT,
        al_map_rgb(255, 255, 255),
        SCREEN_W / 2, 420, ALLEGRO_ALIGN_CENTER,
        player_name);

    // Title Text
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(146, 161, 185),
        SCREEN_W / 2,
        300,
        ALLEGRO_ALIGN_CENTER,
        "Enter Your Name"
    );
    al_draw_text(
        TITLE_FONT,
        al_map_rgb(199, 207, 221),
        SCREEN_W / 2,
        300,
        ALLEGRO_ALIGN_CENTER,
        "Enter Your Name"
    );

    // button
    draw_button(submitButton);
    // button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        800 + 28 + submitButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "Submit"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        800 + 31 + submitButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "Submit"
    );
}

static void submit_destroy(void) {
    destroy_button(&submitButton);
}


Scene create_submit_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "submit";
    scene.init = &submit_init;
    scene.draw = &submit_draw;
    scene.update = &submit_update;
    scene.destroy = &submit_destroy;

    return scene;
}
