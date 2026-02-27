#include "player.h"
#include "game.h"
#include "utility.h"
#include "map.h"
#include "losing_scene.h"

#include <math.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

int maxHealth;
int damageResistance;
int currentHealth;
int score;

ALLEGRO_SAMPLE* walking_audio = NULL;
ALLEGRO_SAMPLE* low_health_warning_audio = NULL;

static bool isCollision(Player* player, Map* map);

Player create_player(char * path, int row, int col){
    Player player;
    memset(&player, 0, sizeof(player));
    
    player.coord = (Point){
        col * TILE_SIZE,
        row * TILE_SIZE
    };
    
    player.speed = 4;
    player.health = maxHealth;
    
    player.image = al_load_bitmap(path);
    if(!player.image){
        game_abort("Error Load Bitmap with path : %s", path);
    }
    
    return player;
}

// Initialize audio
void init_audio() {
    if (!al_install_audio()) {
        game_abort("Failed to initialize audio!");
    }
    if (!al_init_acodec_addon()) {
        game_abort("Failed to initialize audio codecs!");
    }
    if (!al_reserve_samples(1)) {
        game_abort("Failed to reserve samples!");
    }

    walking_audio = al_load_sample("Assets/audio/WalkingA.mp3");
    if (!walking_audio) {
        game_abort("Failed to load walking audio!");
    }

    low_health_warning_audio = al_load_sample("Assets/audio/low_health_warning.mp3");
    if (!low_health_warning_audio) {
        game_abort("Failed to load low health warning audio!");
    }
}

// Clean up audio
void cleanup_audio() {
    if (walking_audio) {
        al_destroy_sample(walking_audio);
    }
    if (low_health_warning_audio) {
        al_destroy_sample(low_health_warning_audio);
    }
}

void update_player(Player * player, Map* map){
    if (currentHealth != player->health) {
        player->health = currentHealth;
    }

    if (player->status == PLAYER_DYING) {
        player->animation_tick = (player->animation_tick + 1) % 64;
        return;
    }

    Point original = player->coord;
    
    // Knockback effect
    if(player->knockback_CD > 0){

        player->knockback_CD--;
        int next_x = player->coord.x + player->speed * cos(player->knockback_angle);
        int next_y = player->coord.y + player->speed * sin(player->knockback_angle);
        Point next;
        next = (Point){next_x, player->coord.y};
        
        if(!isCollision(player, map)){
            player->coord = next;
        }
        
        next = (Point){player->coord.x, next_y};
        if(!isCollision(player, map)){
            player->coord = next;
        }
    }
    
    /*
        [TODO HACKATHON 1-1] FINISHED

        Player Movement
        Adjust the movement by player->speed

        if (keyState[ALLEGRO_KEY_W]) {
            player->coord.y = ...
            player->direction = ...
        }
        if (keyState[ALLEGRO_KEY_S]) {
            player->coord.y = ...
            player->direction = ...
        }
    */

    bool is_moving = false;

    player->status = PLAYER_IDLE;
    if (keyState[ALLEGRO_KEY_W] && (keyState[ALLEGRO_KEY_LSHIFT] || keyState[ALLEGRO_KEY_RSHIFT])) {
        player->coord.y -= player->speed * 1.5;
        player->direction = UP;
        player->status = PLAYER_WALKING;
        
    }
    else if (keyState[ALLEGRO_KEY_W]) {
        player->coord.y -= player->speed; //The coord.y will be subtracted by the value of 'speed' to go UP
        player->direction = UP;
        player->status = PLAYER_WALKING;
    }
    
    if (keyState[ALLEGRO_KEY_S] && (keyState[ALLEGRO_KEY_LSHIFT] || keyState[ALLEGRO_KEY_RSHIFT])) {
        player->coord.y += player->speed * 1.5;
        player->direction = DOWN;
        player->status = PLAYER_WALKING;
        
    }
    else if (keyState[ALLEGRO_KEY_S]) {
        player->coord.y += player->speed; //The coord.y will be added by the value of 'speed' to go DOWN
        player->direction = DOWN;
        player->status = PLAYER_WALKING;
        
    }
    
    // if Collide, snap to the grid to make it pixel perfect
    if(isCollision(player, map)){
        player->coord.y = round((float)original.y / (float)TILE_SIZE) * TILE_SIZE;
    }
    
    /*
        [TODO HACKATHON 1-2] FINSIHED

        Player Movement
        Add/Subtract the movement by player->speed

        if (keyState[ALLEGRO_KEY_A]) {
            player->coord.y = ...
            player->direction = ...
        }
        if (keyState[ALLEGRO_KEY_D]) {
            player->coord.y = ...
            player->direction = ...

    }
    */
    //Similar with Hackathon 1-1 but with A and D

    if (keyState[ALLEGRO_KEY_A] && (keyState[ALLEGRO_KEY_LSHIFT] || keyState[ALLEGRO_KEY_RSHIFT])) {
        player->coord.x -= player->speed * 1.5;
        player->direction = LEFT;
        player->status = PLAYER_WALKING;
    }

    else if (keyState[ALLEGRO_KEY_A]) {
        player->coord.x -= player->speed; //The coord.x will be subtracted by speed to go LEFT
        player->direction = LEFT;
        player->status = PLAYER_WALKING;
    }

    if (keyState[ALLEGRO_KEY_D] && (keyState[ALLEGRO_KEY_LSHIFT] || keyState[ALLEGRO_KEY_RSHIFT])) {
        player->coord.x += player->speed * 1.5;
        player->direction = RIGHT;
        player->status = PLAYER_WALKING;
    }

    else if (keyState[ALLEGRO_KEY_D]) {
        player->coord.x += player->speed; //The coord.x will be subtracted by speed to go RIGHT
        player->direction = RIGHT;
        player->status = PLAYER_WALKING;
    }

    // Play walking audio if the player is moving
    if (is_moving && player->knockback_CD == 0) {
        al_play_sample(walking_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    
    if(isCollision(player, map)){
        player->coord.x = round((float)original.x / (float)TILE_SIZE) * TILE_SIZE;
    }
    
    /*
        [TODO Homework] FINISHED
        
        Calculate the animation tick to draw animation later
    */
    player->animation_tick = (player->animation_tick + 1) % 64;
}


int flag;
void draw_player(Player * player, Point cam){
    int dy = player->coord.y - cam.y; // destiny y axis
    int dx = player->coord.x - cam.x; // destiny x axis
    
    // Change the flag to flip character
    
    /*
        [TODO Homework] FINISHED
        
        Draw Animation of Dying, Walking, and Idle
    */
    int offsetX = 0;
    int offsetY = 0;
    int tint_red = 255;
    if (player->status == PLAYER_IDLE) {
        offsetX = 32 * (int)(player->animation_tick / (64 / 2));
        if (offsetX > 32 * (2 - 1)) offsetX = 32 * (2 - 1);
        offsetY = 0;
        tint_red = player->knockback_CD > 0 ? 0 : 255;
    }

    if (player->status == PLAYER_WALKING) {
        offsetX = 32 * (int)(player->animation_tick / (64 / 4));
        if (offsetX > 32 * (4 - 1)) offsetX = 32 * (4 - 1);
        offsetY = 32;
        if (keyState[ALLEGRO_KEY_D]) flag = 1;
        if (keyState[ALLEGRO_KEY_A]) flag = 0;
        tint_red = player->knockback_CD > 0 ? 0 : 255;
    }

    if (player->status == PLAYER_DYING) {
        offsetX = 32 * (player->animation_tick / (64 / 4));
        if (offsetX > 32 * (4 - 1)) offsetX = 32 * (4 - 1);
        offsetY = 64;
    }

    al_draw_tinted_scaled_bitmap(player->image, al_map_rgb(255, tint_red, tint_red),
        offsetX, offsetY, 32, 32, // source image x, y, width, height
        dx, dy, TILE_SIZE, TILE_SIZE, // destiny x, y, width, height
        flag // Flip or not
    );

    
#ifdef DRAW_HITBOX
    al_draw_rectangle(
        dx, dy, dx + TILE_SIZE, dy + TILE_SIZE,
        al_map_rgb(255, 0, 0), 1
    );
#endif
    
}

void delete_player(Player * player){
    al_destroy_bitmap(player->image);
}

static bool isCollision(Player* player, Map* map){

    if (player->coord.x < 0 ||
        player->coord.y < 0 ||
        (player->coord.x + TILE_SIZE - 1) / TILE_SIZE >= map->col ||
        (player->coord.y + TILE_SIZE - 1) / TILE_SIZE >= map->row)
        return true;

    /*

        [TODO HACKATHON 2-1] FINSIHED
    
        Check every corner of enemy if it's collide or not

        We check every corner if it's collide with the wall/hole or not
        You can activate DRAW_HITBOX in utility.h to see how the collision work

        if(!isWalkable(map->map[...][...])) return true;
        if(!isWalkable(map->map[...][...])) return true;
        if(!isWalkable(map->map[...][...])) return true;
        if(!isWalkable(map->map[...][...])) return true;

    */
        
    //Store the coordinate value of each corner of the PLAYER character
    int left = player->coord.x / TILE_SIZE;
    int top = player->coord.y / TILE_SIZE;
    int right = (player->coord.x + TILE_SIZE - 1) / TILE_SIZE;
    int bottom = (player->coord.y + TILE_SIZE - 1) / TILE_SIZE;

    if (!isWalkable(map->map[top][left])) return true;
    if (!isWalkable(map->map[top][right])) return true;
    if (!isWalkable(map->map[bottom][left])) return true;
    if (!isWalkable(map->map[bottom][right])) return true;
    
    return false;
}

int validWarningSound = 1;
void hitPlayer(Player * player, Point enemy_coord, int damage){
    if (player->knockback_CD == 0) {
        float dY = player->coord.y - enemy_coord.y;
        float dX = player->coord.x - enemy_coord.x;
        float angle = atan2(dY, dX);

        /*
            [TODO Homework] FINISHED

            Game Logic when the player get hit or die

            player->knockback_angle = angle;
            player->knockback_CD = 32;

            player->health = ...
            if(player->health <= 0){

                player->health = 0;
                player->status = ...

                ...
            }
        */
        player->knockback_angle = angle;
        player->knockback_CD = 32;

        int reduce = damage - damageResistance;
        if (reduce < 0) reduce = 0;
        player->health -= reduce;
        currentHealth -= reduce;
        if (validWarningSound && player->health < 25 && player->health > 0) {
            al_play_sample(low_health_warning_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
            validWarningSound = 0; // Ensure the sound is played only once
        }

        if (player->health <= 0) {
            player->health = 0;
            player->status = PLAYER_DYING;
            player->animation_tick = 0;
        }
    }
}
void hitPlayerBullet(Player*player, int damage, float angle) {
    int reduce = damage - damageResistance;
    if (reduce < 0) reduce = 0;
    player->health -= reduce;
    currentHealth -= reduce;
    if (player->health <= 0) {
        player->health = 0;
        player->status = PLAYER_DYING;
        player->animation_tick = 0;
    }
    player->knockback_angle = angle;
    player->knockback_CD = 16;
}
