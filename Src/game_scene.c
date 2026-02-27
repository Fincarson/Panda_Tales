#include <allegro5/allegro.h>
#include <string.h>
#include "game_scene.h"
#include "menu_scene.h"
#include "loading_scene.h"
#include "game.h"
#include "player.h"
#include "map.h"
#include "enemy.h"
#include "weapon.h"
#include "UI.h"
#include "losing_scene.h"
#include "winning_scene.h"
#include "leaderboard.h"
#include "monologue2.h"
#include "animation_b.h"

#include <math.h>

Player player; // Player
Map map; // Map
enemyNode * enemyList; // Enemy List
BulletNode * bulletList; // Bullet List

// Weapon
Weapon weapon; 
int coins_obtained;
int maxHealth;
int currentHealth;
int victory;
int weaponDamage;
int bulletSpeed;
int validBoss;
int validBossDead;
int equipWeapon;
int sniperOwned;

int score;
int validSubmit;
int weaponEquip;

ALLEGRO_BITMAP* HPImage;
ALLEGRO_BITMAP* COINImage;
ALLEGRO_BITMAP* backgroundPic;
ALLEGRO_BITMAP* vignetteImage;

ALLEGRO_BITMAP* SniperImage;
ALLEGRO_BITMAP* GunImage;

int scream = 1;
int pause = 0;
int pauseTimer;
static void init(void){
    player.health = maxHealth;
    currentHealth = maxHealth;

    const char* audio_path = "Assets/audio/shooting.mp3";
    weapon.shooting_audio = al_load_sample(audio_path);
    if (!weapon.shooting_audio) {
        game_abort("Failed to load Audio %s", audio_path);
    }

    const char* audio_path2 = "Assets/audio/low_health_warning.mp3";
    lowHealthWarning = al_load_sample(audio_path2);
    if (!lowHealthWarning) {
        game_abort("Failed to load Audio %s", audio_path2);
    }
    const char* audio_path3 = "Assets/audio/gunB.mp3";
    gunSwitch = al_load_sample(audio_path3);
    if (!gunSwitch) {
        game_abort("Failed to load Audio %s", audio_path3);
    }
    const char* audio_path4 = "Assets/audio/scream.mp3";
    screamSound = al_load_sample(audio_path4);
    if (!screamSound) {
        game_abort("Failed to load Audio %s", audio_path4);
    }


    HPImage = al_load_bitmap("Assets/heart.png");
    COINImage = al_load_bitmap("Assets/coin_icon.png");
    vignetteImage = al_load_bitmap("Assets/low_health.png");
    if (!vignetteImage) {
        game_abort("Failed to load vignette image!");
    }
    victory = 0;

    if (LEVEL == 1) {
        backgroundPic = al_load_bitmap("Assets/loading_dungeon.png");
    }
    else if (LEVEL == 2) {
        backgroundPic = al_load_bitmap("Assets/loading_horror.jpg");
    }
    else if (LEVEL == 3) {
        backgroundPic = al_load_bitmap("Assets/blue.jpg");
    }
    else if (LEVEL == 4 || LEVEL == 5) {
        backgroundPic = al_load_bitmap("Assets/blue.jpg");
    }
    else if (LEVEL == 6) {
        backgroundPic = al_load_bitmap("Assets/yellow_clouds.jpg");
    }
    else if (LEVEL == 7) {
        backgroundPic = al_load_bitmap("Assets/black.webp");
    }
    
    if (!backgroundPic) {
        fprintf(stderr, "Failed to load background image\n");
        return;
    }
    
    initEnemy();
    
    if (LEVEL == 1) {
        map = create_map("Assets/map0.txt", 0);
    }
    else if (LEVEL == 2) {
        map = create_map("Assets/map1.txt", 0);
    }
    else if (LEVEL == 3) {
        map = create_map("Assets/map2.txt", 0);
    }
    else if (LEVEL == 4) {
        map = create_map("Assets/map2.txt", 0);
    }
    else if (LEVEL == 5) {
        map = create_map("Assets/map3.txt", 0);
    }
    else if (LEVEL == 6) {
        map = create_map("Assets/map4.txt", 0);
    }
    else if (LEVEL == 7) {
        map = create_map("Assets/map5.txt", 0);
        change_bgm("None");
    }
    
    SniperImage = al_load_bitmap("Assets/sniper.png");
    GunImage = al_load_bitmap("Assets/guns.png");
    player = create_player("Assets/panda2.png", map.Spawn.x, map.Spawn.y);

    enemyList = createEnemyList();
    bulletList = createBulletList();

    weapon = create_weapon("Assets/guns.png", "Assets/yellow_bullet.png", 17 - currentFireRate*2, 8, weaponDamage);
    
    for(int i=0; i<map.EnemySpawnSize; i++){
        Enemy enemy = createEnemy(map.EnemySpawn[i].x, map.EnemySpawn[i].y, map.EnemyCode[i]);
        insertEnemyList(enemyList, enemy);
    }

    game_log("coord x:%d \n coords y:%d \n", map.Spawn.x, map.Spawn.y);
    weaponEquip = 0;

}
int deathTimer = 64;
int victoryTimer = 64;
int bossTimer = 100;
int weaponTimer = 0;
static void update(void) {
    if (pauseTimer > 0) pauseTimer--;
    if (pause) {
        al_draw_text(
            TITLE_FONT,
            al_map_rgb(255, 255, 255),
            SCREEN_W / 2,
            SCREEN_H/2,
            ALLEGRO_ALIGN_CENTER,
            "PAUSED"
        );
        if (keyState[ALLEGRO_KEY_ESCAPE] && pauseTimer <= 0) {
            pause = 0;
            pauseTimer = 60;
        }
        return;
    }
    if (weaponTimer > 0) weaponTimer--;
    if(keyState[ALLEGRO_KEY_1] && sniperOwned == 1 && weaponTimer == 0){
        weaponEquip = 0;
        al_play_sample(gunSwitch, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        weaponTimer = 60;
        delete_weapon(&weapon);
        weapon = create_weapon("Assets/guns.png", "Assets/yellow_bullet.png", 17 - currentFireRate*2, 8, weaponDamage);
    }
    else if (keyState[ALLEGRO_KEY_2] && sniperOwned == 1 && weaponTimer == 0) {
        weaponEquip = 1;
        al_play_sample(gunSwitch, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        weaponTimer = 60;
        delete_weapon(&weapon);
        weapon = create_weapon("Assets/sniper.png", "Assets/orange_bullet.png", 150 - currentFireRate*2, 8, weaponDamage + 50);
    }
    /*
        [TODO Homework]

        Change the scene if winning/losing to win/lose scene
    */
    if (keyState[ALLEGRO_KEY_ESCAPE] && pauseTimer == 0) {
        pause = 1;
        pauseTimer = 60;
        return;
    }
    if (player.health <= 0) {
        deathTimer--;
        if (deathTimer <= 0) {
            change_scene(create_losing_scene());
            deathTimer = 64;
            return;
        }
    }

    if (victory) {
        victoryTimer--;
        if (victoryTimer <= 0) {
            change_scene(create_winning_scene());
            victoryTimer = 64;
            return;
        }
    }

    if (validBoss) {
        bossTimer--;
        if (bossTimer <= 0) {
            LEVEL++;
            change_scene(create_loading_scene());
            validBoss = 0;
            bossTimer = 64;
            return;
        }
    }

    if (validBossDead && LEVEL == 6) {
        bossTimer--;
        if (scream == 1) {
            al_play_sample(screamSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
            scream = 0;
        }
        if (bossTimer <= 0) {
            LEVEL++;
            change_scene(create_game_scene());
            validBossDead = 0;
            bossTimer = 64;
            return;
        }
    }
    else if (validBossDead && LEVEL == 5) {
        bossTimer--;
        if (scream == 1) {
            al_play_sample(screamSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
            scream = 0;
        }
        if (bossTimer <= 0) {
            LEVEL++;
            change_scene(create_monologue2_scene());
            validBossDead = 0;
            bossTimer = 64;
            return;
        }
    }
    else if (validBossDead){
        bossTimer--;
        if (scream == 1) {
            al_play_sample(screamSound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
            scream = 0;
        }
        if (bossTimer <= 0) {
            LEVEL++;
            change_scene(create_loading_scene());
            validBossDead = 0;
            bossTimer = 64;
            return;
        }
    }

    if (validSubmit) {
        validSubmit = 0;
        change_scene(create_submit_scene());
        return;
    }
    update_player(&player, &map);


    Point Camera;
    /*
        [TODO HACKATHON 1-3] FINISHED
        
        Calcualte the formula for the Camera
        Camera.x = ...
        Camera.y = ...

        Hint: Adjust it based on player position variable, then subtract it with half of the gameplay screen
    */
    Camera = (Point){ 0, 0 };
    Camera.x = player.coord.x - SCREEN_W / 2;
    Camera.y = player.coord.y - SCREEN_H / 2;

    updateEnemyList(enemyList, &map, &player);
    update_weapon(&weapon, bulletList, player.coord, Camera);
    updateBulletList(bulletList, enemyList, &map);
    update_map(&map, player.coord, &coins_obtained);
    
}
int validAudio = 1;
static void draw(void){
    if (pause) return;
    Point Camera;
    /*
        [TODO HACKATHON 1-4] FINISHED
        
        Calcualte the formula for the Camera
        Camera.x = ...
        Camera.y = ...

        Hint: Just copy from the [TODO HACKATHON 1-3]
    */
    Camera = (Point){ 0, 0 };
    Camera.x = player.coord.x - SCREEN_W / 2;
    Camera.y = player.coord.y - SCREEN_H / 2;
    
    // Draw

    draw_map(&map, Camera);
    drawEnemyList(enemyList, Camera);
    drawBulletList(bulletList, Camera);
    draw_player(&player, Camera);
    draw_weapon(&weapon, player.coord, Camera);

    /*
        [TODO Homework]
        
        Draw the UI of Health and Total Coins
    */
    // Low health vignette effect
    if (player.health < maxHealth / 4) { // If health is below 25% of maxHealth
        float alpha = 1.0f - ((float)player.health / (maxHealth / 4)); // Intensity based on health
        ALLEGRO_COLOR tint = al_map_rgba_f(1.0, 1.0, 1.0, alpha); // White tint with varying alpha
        al_draw_tinted_scaled_bitmap(
            vignetteImage, // Bitmap
            tint,          // Tint color
            0, 0,          // Source x, y
            al_get_bitmap_width(vignetteImage), al_get_bitmap_height(vignetteImage), // Source width, height
            0, 0,          // Destination x, y
            SCREEN_W, SCREEN_H, // Destination width, height
            0               // Flags
        );
    }

    if (player.health > maxHealth) {
        validAudio = 1;
        al_draw_tinted_scaled_bitmap(HPImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 25, 25, 300, 300, 0);
        char HP[100];
        snprintf(HP, 100, "%d", player.health);
        al_draw_text(
            P1_FONT,
            al_map_rgb(173, 216, 230),
            200, 75,
            ALLEGRO_ALIGN_CENTER,
            HP
        );
    }
    else if (player.health < maxHealth / 4) {
        if (validAudio &&  LEVEL != 4) {
            al_play_sample(lowHealthWarning, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
            validAudio = 0;
        }
        al_draw_tinted_scaled_bitmap(HPImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 25, 25, 300, 300, 0);
        char HP[100];
        snprintf(HP, 100, "%d", player.health);
        al_draw_text(
            P1_FONT,
            al_map_rgb(255, 128, 128),
            200, 75,
            ALLEGRO_ALIGN_CENTER,
            HP
        );
    }
    else {
        validAudio = 1;
        al_draw_tinted_scaled_bitmap(HPImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 25, 25, 300, 300, 0);
        char HP[1000];
        snprintf(HP, 100, "%d", player.health);
        al_draw_text(
            P1_FONT,
            al_map_rgb(225, 225, 225),
            200, 75,
            ALLEGRO_ALIGN_CENTER,
            HP
        );
    }
    

    al_draw_tinted_scaled_bitmap(COINImage, al_map_rgb(255, 255, 255), 0, 0, 64, 64, 45, 140, 450, 450, 0);
    char coin[10000];
    snprintf(coin, 100, "%d", coins_obtained);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225),
        200, 175,
        ALLEGRO_ALIGN_CENTER,
        coin
    );

    char scoreText[100];
    snprintf(scoreText, 100, "Score: %d", score);
    al_draw_text(
        P1_FONT,
        al_map_rgb(225, 225, 225), // Greyish white
        SCREEN_W - 50,            // X-position (right side)
        25,                       // Y-position (top margin)
        ALLEGRO_ALIGN_RIGHT,      // Align text to the right
        scoreText
    );
    ALLEGRO_BITMAP* weaponImage = (weaponEquip == 0) ? GunImage : SniperImage;
    if (weaponImage) {
        int imageWidth = al_get_bitmap_width(weaponImage);
        int imageHeight = al_get_bitmap_height(weaponImage);
        al_draw_scaled_bitmap(
            weaponImage,
            0, 0,
            imageWidth, imageHeight,
            SCREEN_W - 300, // Position at the bottom right
            SCREEN_H - 300,
            250, 250,
            0
        );
    }
}

static void destroy(void){
    delete_player(&player);
    delete_weapon(&weapon);
    destroy_map(&map);
    destroyBulletList(bulletList);
    destroyEnemyList(enemyList);
    terminateEnemy();
}


Scene create_game_scene(void){
    Scene scene;
    memset(&scene, 0, sizeof(Scene));
    
    scene.name = "game";
    scene.init = &init;
    scene.draw = &draw;
    scene.update = &update;
    scene.destroy = &destroy;
    
    return scene;
}
