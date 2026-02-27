#include <allegro5/allegro.h>
#include "setting_scene.h"
#include "menu_scene.h"
#include "utility.h"
#include "UI.h"
#include "game.h"
#include "leaderboard.h"

static Button backButton;
static Button leaderboardButton; // Added Leaderboard button

static ALLEGRO_BITMAP* sliderImage;
static ALLEGRO_BITMAP* sliderHoveredImage;
static RecArea bgmSlider;
static RecArea sfxSlider;
static float bgmSliderPos;
static float sfxSliderPos;

ALLEGRO_BITMAP* backgroundPic;
ALLEGRO_SAMPLE_INSTANCE* BGM_INSTANCE;
ALLEGRO_SAMPLE* BGM;



static void init(void) {
    sliderImage = al_load_bitmap("Assets/slider.png");
    sliderHoveredImage = al_load_bitmap("Assets/slider_hovered.png");
    if (!sliderImage || !sliderHoveredImage) {
        game_abort("Failed to load slider images");
    }
    backgroundPic = al_load_bitmap("Assets/setting.jpg");

    const char* audio_path = "Assets/audio/button.mp3";
    buttonSound = al_load_sample(audio_path);
    if (!buttonSound) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    // Increase slider width to 1000
    bgmSlider = (RecArea){ SCREEN_W / 2 - 500, 200, 1000, 20 };
    sfxSlider = (RecArea){ SCREEN_W / 2 - 500, 300, 1000, 20 };

    // Initialize slider positions based on current volume levels
    bgmSliderPos = bgmSlider.x + (BGM_VOLUME * bgmSlider.w);
    sfxSliderPos = sfxSlider.x + (SFX_VOLUME * sfxSlider.w);

    leaderboardButton = button_create(SCREEN_W / 2 - 200, 550, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
    backButton = button_create(SCREEN_W / 2 - 200, 950, 400, 100, "Assets/UI_Button.png", "Assets/UI_Button_hovered.png");
}



static void update(void) {
    if (mouseState.buttons) {
        Point mouse = { mouseState.x, mouseState.y };

        if (mouse.x > bgmSlider.x && mouse.x < bgmSlider.x + bgmSlider.w &&
            mouse.y > bgmSlider.y && mouse.y < bgmSlider.y + bgmSlider.h) {
            bgmSliderPos = mouse.x;
            BGM_VOLUME = (bgmSliderPos - bgmSlider.x) / bgmSlider.w;
            al_set_sample_instance_gain(BGM_INSTANCE, BGM_VOLUME);
        }

        if (mouse.x > sfxSlider.x && mouse.x < sfxSlider.x + sfxSlider.w &&
            mouse.y > sfxSlider.y && mouse.y < sfxSlider.y + sfxSlider.h) {
            sfxSliderPos = mouse.x;
            SFX_VOLUME = (sfxSliderPos - sfxSlider.x) / sfxSlider.w;
        }
    }

    update_button(&leaderboardButton);
    if (mouseState.buttons && leaderboardButton.hovered == true) {
        al_play_sample(buttonSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        change_scene(create_leaderboard_scene());
    }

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
    // button
    draw_button(leaderboardButton);
    // Leaderboard button text
    al_draw_text(
        P2_FONT,
        al_map_rgb(66, 76, 110),
        SCREEN_W / 2,
        550 + 28 + leaderboardButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "LEADERBOARD"
    );
    al_draw_text(
        P2_FONT,
        al_map_rgb(225, 225, 225),
        SCREEN_W / 2,
        550 + 31 + leaderboardButton.hovered * 11,
        ALLEGRO_ALIGN_CENTER,
        "LEADERBOARD"
    );

    draw_button(backButton);
    // Back button text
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

    al_draw_scaled_bitmap(
        sliderImage,
        0, 0,
        al_get_bitmap_width(sliderImage),
        al_get_bitmap_height(sliderImage),
        bgmSlider.x, bgmSlider.y,
        bgmSlider.w, bgmSlider.h,
        0
    );
    al_draw_scaled_bitmap(
        sliderHoveredImage,
        0, 0,
        al_get_bitmap_width(sliderHoveredImage),
        al_get_bitmap_height(sliderHoveredImage),
        bgmSliderPos - 10, bgmSlider.y - 5,
        20, 30,
        0
    );
    al_draw_text(P2_FONT, al_map_rgb(255, 255, 255), SCREEN_W / 2, bgmSlider.y - 40, ALLEGRO_ALIGN_CENTER, "BGM Volume");

    al_draw_scaled_bitmap(
        sliderImage,
        0, 0,
        al_get_bitmap_width(sliderImage),
        al_get_bitmap_height(sliderImage),
        sfxSlider.x, sfxSlider.y,
        sfxSlider.w, sfxSlider.h,
        0
    );
    al_draw_scaled_bitmap(
        sliderHoveredImage,
        0, 0,
        al_get_bitmap_width(sliderHoveredImage),
        al_get_bitmap_height(sliderHoveredImage),
        sfxSliderPos - 10, sfxSlider.y - 5,
        20, 30,
        0
    );
    al_draw_text(P2_FONT, al_map_rgb(255, 255, 255), SCREEN_W / 2, sfxSlider.y - 40, ALLEGRO_ALIGN_CENTER, "SFX Volume");
}

static void destroy(void) {
    destroy_button(&leaderboardButton);
    destroy_button(&backButton);
}

Scene create_setting_scene(void) {
    Scene scene;
    memset(&scene, 0, sizeof(Scene));

    scene.name = "setting";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;

    return scene;
}
