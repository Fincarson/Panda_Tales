#include <allegro5/allegro.h>
#include "shop.h"
#include "shop2.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "game_scene.h"
#include "loading_scene.h"

static Button continueButton;
static Button buyHPButton;
static Button buyATKButton;
static Button buySHIELDButton;
static Button nextPageButton;

ALLEGRO_BITMAP* HPImage;
ALLEGRO_BITMAP* COINImage;
ALLEGRO_BITMAP* ATTACKImage;
ALLEGRO_BITMAP* SHIELDImage;
ALLEGRO_BITMAP* backgroundPic;

int coins_obtained;
int maxHealth;
int weaponDamage;
int LEVEL;

static void init(void) {
    continueButton = button_create(SCREEN_W / 2 - 200, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    nextPageButton = button_create(SCREEN_W / 2 + 400, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    buyHPButton = button_create(SCREEN_W / 2 - 685, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    buyATKButton = button_create(SCREEN_W / 2 - 200, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    buySHIELDButton = button_create(SCREEN_W - 685, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");

    HPImage = al_load_bitmap("Assets/heart.png");
    COINImage = al_load_bitmap("Assets/coin_icon.png");
    ATTACKImage = al_load_bitmap("Assets/attack.png");
    SHIELDImage = al_load_bitmap("Assets/shield.png");
    backgroundPic = al_load_bitmap("Assets/shop.jpg");

    const char* audio_path = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }
    const char* audio_path2 = "Assets/audio/money3.mp3";
    buySound = al_load_sample(audio_path2);
    if (!buySound) {
        game_abort("Failed to load Audio %s", audio_path2);
    }
    const char* audio_path3 = "Assets/audio/denied.mp3";
    denied = al_load_sample(audio_path3);
    if (!denied) {
        game_abort("Failed to load Audio %s", audio_path3);
    }
}

int button_delay;
static void update(void) {
    update_button(&continueButton);
    update_button(&nextPageButton);
    update_button(&buyHPButton);
    update_button(&buyATKButton);
    update_button(&buySHIELDButton);

    button_delay--;
    if (button_delay < 0) button_delay = 0;

    if (mouseState.buttons && continueButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        LEVEL++;
        change_scene(create_loading_scene());
    }
    if (mouseState.buttons && nextPageButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_shop2_scene());
    }
    if (mouseState.buttons && buyHPButton.hovered == true && coins_obtained >= 20 && button_delay <= 0) {
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        coins_obtained -= 20;
        maxHealth += 10;
        button_delay = 30;
    }
    else if (mouseState.buttons && buyHPButton.hovered == true && coins_obtained < 20 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
    }

    if (mouseState.buttons && buyATKButton.hovered == true && coins_obtained >= 10 && button_delay <= 0) {
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        coins_obtained -= 10;
        weaponDamage += 2;
        button_delay = 30;
    }
    else if (mouseState.buttons && buyATKButton.hovered == true && coins_obtained < 10 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
    }

    if (mouseState.buttons && buySHIELDButton.hovered == true && coins_obtained >= 15 && button_delay <= 0) {
        coins_obtained -= 15;
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        damageResistance += 1; // Increase defense
        button_delay = 30;
    }
    else if (mouseState.buttons && buySHIELDButton.hovered == true && coins_obtained < 15 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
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



    al_draw_tinted_scaled_bitmap(HPImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 25, 25, 300, 300, 0);
    char HP[100];
    snprintf(HP, 100, "%d", maxHealth);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        200, 75,
        ALLEGRO_ALIGN_CENTER,
        HP
    );

    al_draw_tinted_scaled_bitmap(COINImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 45, 140, 450, 450, 0);
    char coin[100];
    snprintf(coin, 100, "%d", coins_obtained);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        200, 175,
        ALLEGRO_ALIGN_CENTER,
        coin
    );

    // Fill the rectangle (HEALTH)
    al_draw_filled_rectangle(
        300, 250, // Top-left corner
        650, 750, // Bottom-right corner
        al_map_rgba(25, 25, 25, 192)
    );
    al_draw_rectangle(
        300, 250, // Top-left corner
        650, 750, // Bottom-right corner
        al_map_rgb(255, 0, 0),
        5  // Border thickness
    );

    // Fill the rectangle in the middle (ATTACK)
    al_draw_filled_rectangle(
        (SCREEN_W / 2) - 175, 250, // Top-left corner (centered horizontally)
        (SCREEN_W / 2) + 175, 750, // Bottom-right corner (centered horizontally)
        al_map_rgba(25, 25, 25, 192) // Color
    );
    al_draw_rectangle(
        (SCREEN_W / 2) - 175, 250, // Top-left corner
        (SCREEN_W / 2) + 175, 750, // Bottom-right corner
        al_map_rgb(255, 255, 0), // Border color
        5  // Border thickness
    );

    // Fill the rectangle on the right side (DEFENSE)
    al_draw_filled_rectangle(
        SCREEN_W - 650, 250, // Top-left corner (right side of screen)
        SCREEN_W - 300, 750, // Bottom-right corner
        al_map_rgba(25, 25, 25, 192) // Color
    );
    al_draw_rectangle(
        SCREEN_W - 650, 250, // Top-left corner
        SCREEN_W - 300, 750, // Bottom-right corner
        al_map_rgb(0, 0, 255), // Border color
        5  // Border thickness
    );

    // button
    draw_button(continueButton);
    draw_button(buyHPButton);
    draw_button(buyATKButton);
    draw_button(buySHIELDButton);
    //button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        950 + 28 + continueButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "NEXT LEVEL"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        950 + 31 + continueButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "NEXT LEVEL"
    );
    draw_button(nextPageButton);
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2 + 600, // Center text on the button
        950 + 28 + nextPageButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "NEXT PAGE"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2 + 600,
        950 + 31 + nextPageButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "NEXT PAGE"
    );



    al_draw_tinted_scaled_bitmap(
        HPImage,
        al_map_rgb(255, 255, 255), // No tint
        0, 0,
        64, 64, // Original dimensions of the image
        SCREEN_W / 2 - 580 - 30,  // X position (centered above the button)
        270,                // Y position (above the button)
        500, 500,                 // Scaled width and height
        0                          // Flags
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255), // White color
        SCREEN_W / 2 - 485,  // Center the text relative to the image
        550,                 // Position just below the image
        ALLEGRO_ALIGN_CENTER,
        "+ Max HP"
    );
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2 - 485, 650,
        ALLEGRO_ALIGN_CENTER,
        HP
    );

    al_draw_tinted_scaled_bitmap(
        ATTACKImage, // Placeholder for weapon damage icon
        al_map_rgb(255, 255, 255), // No tint
        0, 0,
        500, 500, // Original dimensions of the image
        (SCREEN_W / 2)- 75, // Center the image horizontally in the middle box
        300,                 // Y position
        150, 150,            // Scaled width and height
        0                    // Flags
    );

    // Draw the text "+ Attack" below the icon
    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255), // White color
        (SCREEN_W / 2),           // Center the text horizontally
        550,                      // Position just below the image
        ALLEGRO_ALIGN_CENTER,
        "+ Attack"
    );
    // Display current weapon damage value
    char atk[100];
    snprintf(atk, 100, "%d", weaponDamage);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225), // Greyish white
        (SCREEN_W / 2),           // Center the text horizontally
        650,                      // Position below "+ Attack"
        ALLEGRO_ALIGN_CENTER,
        atk
    );


    // Draw resistance icon or placeholder (if you have an icon, replace with it)
    al_draw_tinted_scaled_bitmap(
        SHIELDImage, // Placeholder for resistance icon
        al_map_rgb(255, 255, 255), // No tint
        0, 0,
        500, 500, // Original dimensions of the image
        SCREEN_W - 600, // Center the image horizontally in the right box
        240,                 // Y position
        380, 380,            // Scaled width and height
        0                    // Flags
    );

    // Draw the text "+ Resistance" below the icon
    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255), // White color
        SCREEN_W - 485,           // Center the text horizontally
        550,                      // Position just below the image
        ALLEGRO_ALIGN_CENTER,
        "+ Resistance"
    );

    // Display current resistance value
    char res[100];
    snprintf(res, 100, "%d", damageResistance);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225), // Greyish white
        SCREEN_W - 485,           // Center the text horizontally
        650,                      // Position below "+ Resistance"
        ALLEGRO_ALIGN_CENTER,
        res
    );

    if (coins_obtained >= 20) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(66, 76, 110),
            SCREEN_W / 2 - 480,
            770 + 28 + buyHPButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 20"
        );
            al_draw_text(
            P2_FONT,
            al_map_rgb(225, 225, 225),
            SCREEN_W / 2 - 480,
            770 + 31 + buyHPButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 20"
        );
    }
    else if (coins_obtained < 20) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W / 2 - 480,
            770 + 28 + buyHPButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 20"
        );
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W / 2 - 480,
            770 + 31 + buyHPButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 20"
        );
    }

    //ATTACK BUTTON
    if (coins_obtained >= 10) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(66, 76, 110),
            SCREEN_W / 2,
            770 + 28 + buyATKButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 10"
        );
        al_draw_text(
            P2_FONT,
            al_map_rgb(225, 225, 225),
            SCREEN_W / 2,
            770 + 31 + buyATKButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 10"
        );
    }
    else if (coins_obtained < 10) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W / 2,
            770 + 28 + buyATKButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 10"
        );
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W / 2,
            770 + 31 + buyATKButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 10"
        );
    }


    // SHIELD BUTTON
    if (coins_obtained >= 15) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(66, 76, 110),
            SCREEN_W - 480,
            770 + 28 + buySHIELDButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 15"
        );
        al_draw_text(
            P2_FONT,
            al_map_rgb(225, 225, 225),
            SCREEN_W - 480,
            770 + 31 + buySHIELDButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 15"
        );
    }
    else if (coins_obtained < 15) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W - 480,
            770 + 28 + buySHIELDButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 15"
        );
        al_draw_text(
            P2_FONT,
            al_map_rgb(200, 0, 0),
            SCREEN_W - 480,
            770 + 31 + buySHIELDButton.hovered * 11,
            ALLEGRO_ALIGN_CENTER,
            "BUY 15"
        );
    }
    
}

static void destroy(void) {
    destroy_button(&continueButton);
    destroy_button(&nextPageButton);
    destroy_button(&buyATKButton);
    destroy_button(&buyHPButton);
    destroy_button(&buySHIELDButton);
}

Scene create_shop_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "shop";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
