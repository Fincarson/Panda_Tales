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
static Button buySniperButton;
static Button buyBulletSpeedButton;
static Button buyFireRateButton; // Added Fire Rate button
static Button prevPageButton; // Previous Page Button

ALLEGRO_BITMAP* SniperImage;
ALLEGRO_BITMAP* COINImage;
ALLEGRO_BITMAP* BulletSpeedImage;
ALLEGRO_BITMAP* FireRateImage; // Added Fire Rate image
ALLEGRO_BITMAP* backgroundPic;
ALLEGRO_BITMAP* HPImage;

int coins_obtained;
int bulletSpeed;
int fireRate; // Added Fire Rate variable
int maxHealth;
int LEVEL;
int currentFireRate;
int sniperOwned;

static void init(void) {
    continueButton = button_create(SCREEN_W / 2 - 200, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    prevPageButton = button_create(SCREEN_W / 2 - 800, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png"); // New button on the left
    buySniperButton = button_create(SCREEN_W / 2 - 685, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    buyBulletSpeedButton = button_create(SCREEN_W / 2 - 200, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    buyFireRateButton = button_create(SCREEN_W - 685, 770, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png"); // Added Fire Rate button

    SniperImage = al_load_bitmap("Assets/sniper.png");         // Sniper image for box
    COINImage = al_load_bitmap("Assets/coin_icon.png");
    BulletSpeedImage = al_load_bitmap("Assets/bullet_speed.png");
    FireRateImage = al_load_bitmap("Assets/bullet_speed.png"); // Added Fire Rate image
    backgroundPic = al_load_bitmap("Assets/shop.jpg");

    HPImage = al_load_bitmap("Assets/heart.png");              // Heart image for top-left corner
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
    update_button(&prevPageButton); // Update the new Previous Page button
    update_button(&buySniperButton);
    update_button(&buyBulletSpeedButton);
    update_button(&buyFireRateButton); // Update Fire Rate button

    button_delay--;
    if (button_delay < 0) button_delay = 0;

    if (mouseState.buttons && continueButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        LEVEL++;
        change_scene(create_loading_scene());
    }
    if (mouseState.buttons && prevPageButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_shop_scene());
    }
    if (mouseState.buttons && buySniperButton.hovered == true && coins_obtained >= 100 && button_delay <= 0) {
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        sniperOwned = 1;
        coins_obtained -= 100;
        button_delay = 30;
    }
    else if (mouseState.buttons && buySniperButton.hovered == true && coins_obtained >= 100 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
    }
    if (mouseState.buttons && buyBulletSpeedButton.hovered == true && coins_obtained >= 50 && button_delay <= 0) {
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        coins_obtained -= 50;
        bulletSpeed++;
        button_delay = 30;
    }
    else if (mouseState.buttons && buyBulletSpeedButton.hovered == true && coins_obtained < 50 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
    }
    if (mouseState.buttons && buyFireRateButton.hovered == true && coins_obtained >= 30 && button_delay <= 0) {
        al_play_sample(buySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        coins_obtained -= 30;
        currentFireRate++;
        button_delay = 30;
    }
    else if (mouseState.buttons && buyFireRateButton.hovered == true && coins_obtained < 30 && button_delay <= 0) {
        al_play_sample(denied, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        button_delay = 30;
    }
}

static void draw(void) {
    al_init_image_addon();
    int blur_scale_factor = 1;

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

    al_set_target_bitmap(old_target);
    al_draw_scaled_bitmap(
        temp_bitmap,
        0, 0,
        al_get_bitmap_width(temp_bitmap), al_get_bitmap_height(temp_bitmap),
        0, 0,
        SCREEN_W, SCREEN_H,
        0
    );

    al_destroy_bitmap(temp_bitmap);

    al_draw_filled_rectangle(
        0, 0, SCREEN_W, SCREEN_H,
        al_map_rgba(0, 0, 0, 128)
    );

    // Draw heart in the top-left corner
    al_draw_tinted_scaled_bitmap(HPImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 25, 25, 300, 300, 0);
    char sniper[100];
    snprintf(sniper, 100, "%d", maxHealth);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        200, 75,
        ALLEGRO_ALIGN_CENTER,
        sniper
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

    al_draw_filled_rectangle(
        300, 250,
        650, 750,
        al_map_rgba(25, 25, 25, 192)
    );
    al_draw_rectangle(
        300, 250,
        650, 750,
        al_map_rgb(255, 0, 0),
        5
    );

    al_draw_filled_rectangle(
        (SCREEN_W / 2) - 175, 250,
        (SCREEN_W / 2) + 175, 750,
        al_map_rgba(25, 25, 25, 192)
    );
    al_draw_rectangle(
        (SCREEN_W / 2) - 175, 250,
        (SCREEN_W / 2) + 175, 750,
        al_map_rgb(255, 255, 0),
        5
    );

    // Fire Rate box
    al_draw_filled_rectangle(
        SCREEN_W - 650, 250,
        SCREEN_W - 300, 750,
        al_map_rgba(25, 25, 25, 192)
    );
    al_draw_rectangle(
        SCREEN_W - 650, 250,
        SCREEN_W - 300, 750,
        al_map_rgb(0, 255, 255),
        5
    );

    draw_button(continueButton);
    draw_button(prevPageButton);
    if(sniperOwned == 0) draw_button(buySniperButton);
    draw_button(buyBulletSpeedButton);
    draw_button(buyFireRateButton); // Draw Fire Rate button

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
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2 - 600, // Position the text for the Previous Page button
        950 + 28 + prevPageButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "PREVIOUS PAGE"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2 - 600,
        950 + 31 + prevPageButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "PREVIOUS PAGE"
    );

    // Draw sniper image in the box
    al_draw_tinted_scaled_bitmap(
        SniperImage,
        al_map_rgb(255, 255, 255),
        0, 0,
        64, 64,
        SCREEN_W / 2 - 580 - 30,
        270,
        500, 500,
        0
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255),
        SCREEN_W / 2 - 485,
        550,
        ALLEGRO_ALIGN_CENTER,
        "Sniper"
    );
    if (sniperOwned == 1) {
        al_draw_text(
            P2_FONT,
            al_map_rgb(255, 255, 255),
            SCREEN_W / 2 - 485,
            650,
            ALLEGRO_ALIGN_CENTER,
            "Owned"
        );
    }

    al_draw_tinted_scaled_bitmap(
        BulletSpeedImage,
        al_map_rgb(255, 255, 255),
        0, 0,
        500, 500,
        (SCREEN_W / 2) - 75,
        300,
        150, 150,
        0
    );

    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255),
        (SCREEN_W / 2),
        550,
        ALLEGRO_ALIGN_CENTER,
        "+ Bullet Speed"
    );
    char bullet[100];
    snprintf(bullet, 100, "%d", bulletSpeed);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        (SCREEN_W / 2),
        650,
        ALLEGRO_ALIGN_CENTER,
        bullet
    );

    // Draw fire rate image in the box
    al_draw_tinted_scaled_bitmap(
        FireRateImage, // Assuming FireRateImage is loaded and available
        al_map_rgb(255, 255, 255), // No tint
        0, 0,
        500, 500, // Original dimensions of the image
        SCREEN_W - 550, // X position (centered above the button)
        300,            // Y position (above the button)
        150, 150,       // Scaled width and height
        0               // Flags
    );

    // Draw the text "+ Fire Rate" below the icon
    al_draw_text(
        P2_FONT,
        al_map_rgb(255, 255, 255), // White color
        SCREEN_W - 485,           // Center the text relative to the image
        550,                      // Position just below the image
        ALLEGRO_ALIGN_CENTER,
        "+ Fire Rate"
    );

    // Display current fire rate value
    char fireRate[100];
    snprintf(fireRate, 100, "%d", currentFireRate); // Assuming currentFireRate is the variable
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225), // Greyish white
        SCREEN_W - 485,           // Center the text horizontally
        650,                      // Position below "+ Fire Rate"
        ALLEGRO_ALIGN_CENTER,
        fireRate
    );

    // BUY text for Sniper
    if (coins_obtained >= 100 && sniperOwned == 0) {
        al_draw_text(P2_FONT, al_map_rgb(66, 76, 110), SCREEN_W / 2 - 480, 770 + 28 + buySniperButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 100");
        al_draw_text(P2_FONT, al_map_rgb(225, 225, 225), SCREEN_W / 2 - 480, 770 + 28 + buySniperButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 100");
    }
    else if(coins_obtained < 100 && sniperOwned == 0){
        al_draw_text(P2_FONT, al_map_rgb(200, 0, 0), SCREEN_W / 2 - 480, 770 + 28 + buySniperButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 100");
    }

    // BUY text for Bullet Speed
    if (coins_obtained >= 50) {
        al_draw_text(P2_FONT, al_map_rgb(66, 76, 110), SCREEN_W / 2, 770 + 28 + buyBulletSpeedButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 50");
        al_draw_text(P2_FONT, al_map_rgb(225, 225, 225), SCREEN_W / 2, 770 + 31 + buyBulletSpeedButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 50");
    }
    else {
        al_draw_text(P2_FONT, al_map_rgb(200, 0, 0), SCREEN_W / 2, 770 + 28 + buyBulletSpeedButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 50");
        al_draw_text(P2_FONT, al_map_rgb(200, 0, 0), SCREEN_W / 2, 770 + 31 + buyBulletSpeedButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 50");
    }

    // BUY text for Fire Rate
    if (coins_obtained >= 30) {
        al_draw_text(P2_FONT, al_map_rgb(66, 76, 110), SCREEN_W - 480, 770 + 28 + buyFireRateButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 30");
        al_draw_text(P2_FONT, al_map_rgb(225, 225, 225), SCREEN_W - 480, 770 + 31 + buyFireRateButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 30");
    }
    else {
        al_draw_text(P2_FONT, al_map_rgb(200, 0, 0), SCREEN_W - 480, 770 + 28 + buyFireRateButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 30");
        al_draw_text(P2_FONT, al_map_rgb(200, 0, 0), SCREEN_W - 480, 770 + 31 + buyFireRateButton.hovered * 11, ALLEGRO_ALIGN_CENTER, "BUY 30");
    }
}

static void destroy(void) {
    destroy_button(&continueButton);
    destroy_button(&prevPageButton);
    destroy_button(&buySniperButton);
    destroy_button(&buyBulletSpeedButton);
    destroy_button(&buyFireRateButton);
}

Scene create_shop2_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "shop";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
