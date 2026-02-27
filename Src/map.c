#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "player.h"

#include "map.h"

int victory;
int currentHealth;
int LEVEL;
int validBoss;
int score;
int validSubmit;

ALLEGRO_BITMAP* backgroundPic;

/*
    [OFFSET CALCULATOR FUNCTIONS]
      You might want to modify this functions if you are using different assets
      In short, this functions help us to find which asset to draw
 */
static void get_map_offset(Map * map);
static Point get_wall_offset_assets(Map * map, int i, int j);
static Point get_floor_offset_assets(Map * map, int i, int j);
static Point get_hole_offset_assets(Map * map, int i, int j);
static const int offset = 16;


static bool tile_collision(Point player, Point tile_coord);

Map create_map(char * path, uint8_t type){
    if (LEVEL == 1) {
        backgroundPic = al_load_bitmap("Assets/dungeon_background.jpg");
    }
    else if (LEVEL == 2 || LEVEL == 3 || LEVEL == 4) {
        backgroundPic = al_load_bitmap("Assets/blue.jpg");
    }
    
    const char* audio_path = "Assets/audio/win.mp3";
    trophySound = al_load_sample(audio_path);
    if (!trophySound) {
        game_abort("Failed to load Audio %s", audio_path);
    }
    Map map;

    memset(&map, 0, sizeof(Map));
    
    FILE * f = fopen(path, "r");
    if(!f){
        game_abort("Can't load map file : %s", path);
    }
    
    game_log("Using %s to load the map", path);
    
    fscanf(f, "%d %d", &map.row, &map.col);
    char ch;
    
    // Map Array
    map.map = (uint8_t **) malloc(map.row * sizeof(uint8_t *));
    for(int i=0; i<map.row; i++){
        map.map[i] = (uint8_t *) malloc(map.col * sizeof(uint8_t));
    }
    
    // Map Offset Resource Pack Array
    map.offset_assets = (Point **) malloc(map.row * sizeof(Point *));
    for(int i=0; i<map.row; i++){
        map.offset_assets[i] = (Point *) malloc(map.col * sizeof(Point));
    }

    int coin_counter = 0;
    
    // Scan the map to the array
    int door_counter = 0;
    for(int i = 0; i < map.row; i++){
        for(int j = 0; j < map.col; j++){
            fscanf(f, " %c", &ch);
            
            switch(ch)
            {
                case '#': // Case Wall
                    map.map[i][j] = WALL;
                    break;

                case '.': // Case Floor
                    map.map[i][j] = FLOOR;
                    break;

                case 'P': // Spawn Point
                    map.map[i][j] = FLOOR;
                    map.Spawn = (Point){i, j};
                    break;

                case 'S': // Slime Enemy
                    map.map[i][j] = FLOOR;
                    map.EnemyCode[map.EnemySpawnSize] = ch;
                    map.EnemySpawn[map.EnemySpawnSize++] = (Point){i, j};
                    break;

                case 'Z': // Slime Enemy
                    map.map[i][j] = FLOOR;
                    map.EnemyCode[map.EnemySpawnSize] = ch;
                    map.EnemySpawn[map.EnemySpawnSize++] = (Point){ i, j };
                    break;

                case 'C': // Coins
                    map.map[i][j] = COIN;
                    coin_counter++;
                    break;

                case '_': // Nothing
                    map.map[i][j] = HOLE;
                    break;

                case 'T':
                    map.map[i][j] = TROPHY;
                    break;

                case 'H':
                    map.map[i][j] = POTION;
                    break;

                case 'A':
                    map.map[i][j] = INVIS_A;
                    break;

                case 'M':
                    map.map[i][j] = GRAVE;
                    break;

                default: // If not determined, set it as black
                    map.map[i][j] = NOTHING;
                    break;
            }
        }
    }
    
    map.assets = al_load_bitmap("Assets/map_packets.png");
    if(!map.assets){
        game_abort("Can't load map assets");
    }

    map.coin_assets = al_load_bitmap("Assets/coins.png");
    if (!map.coin_assets) {
        game_abort("Can't load coin assets");
    }

    map.potion_assets = al_load_bitmap("Assets/heart.png");
    if (!map.potion_assets) {
        game_abort("Can't load heart assets");
    }

    map.trophy_assets = al_load_bitmap("Assets/trophy.png");
    if (!map.trophy_assets) {
        game_abort("Can't load trophy assets");
    }

    map.invisA_assets = al_load_bitmap("Assets/invis.png");
    if (!map.trophy_assets) {
        game_abort("Can't load trophy assets");
    }
    map.grave_assets = al_load_bitmap("Assets/panda.png");
    if (!map.trophy_assets) {
        game_abort("Can't load grave assets");
    }
    
    // load the offset for each tiles type
    get_map_offset(&map);

    map.coin_audio = al_load_sample("Assets/audio/coins.mp3");
    if (!map.coin_audio) {
        game_abort("Can't load coin audio");
    }

    map.potion_audio = al_load_sample("Assets/audio/heal_up.mp3");
    if (!map.potion_audio) {
        game_abort("Can't load potion audio");
    }

    fclose(f);
    
    return map;
}

int coin_animation_tick = 0;
int disappearing_coin_tick[MAX_MAP_ROW][MAX_MAP_COL] = { 0 };
int trophy_animation_tick = 0;

int slow_down_coin = 25;
int slow_down_trophy = 15;
int slow_disappearing = 10;

int offsetX = 0;
int offsetY = 0;
void draw_map(Map * map, Point cam){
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
        al_map_rgba(0, 0, 0, 200) // Semi-transparent black
    );


    // Draw map based on the camera point coordinate
    /*al_clear_to_color(al_map_rgb(24, 20, 37));*/
    for(int i=0; i<map->row; i++){
        for(int j=0; j<map->col; j++){

            int dy = i * TILE_SIZE - cam.y; // destiny y axis
            int dx = j * TILE_SIZE - cam.x; // destiny x axis
            
            Point offset_asset = map->offset_assets[i][j];
            
            al_draw_scaled_bitmap(map->assets, // image
                                  offset_asset.x, offset_asset.y, 16, 16, // source x, source y, width, height
                                  dx, dy, TILE_SIZE, TILE_SIZE, // destiny x, destiny y, destiny width, destiny height
                                  0 // flag : set 0
                                  );

            switch(map->map[i][j]){
                case COIN:
                    if (map->coin_stat[i][j] == APPEAR) {
                        if (slow_down_coin >= 0) slow_down_coin--;
                        else {
                            slow_down_coin = 25;
                            if (coin_animation_tick >= 7) coin_animation_tick = 0;
                            coin_animation_tick++;
                        }
                        offsetX = 16 * coin_animation_tick;
                        offsetY = 0;
                    }

                    else if (map->coin_stat[i][j] == DISAPPEARING) {
                        if (slow_disappearing >= 0) slow_disappearing--;
                        else {
                            slow_disappearing = 10;
                            if (disappearing_coin_tick[i][j] >= 7) {
                                map->coin_stat[i][j] = DISAPPEAR;
                                map->map[i][j] = FLOOR;
                            }
                            disappearing_coin_tick[i][j]++;
                        }
                        offsetX = 16 * disappearing_coin_tick[i][j];
                        offsetY = 16;
                    }
                    
                    al_draw_scaled_bitmap(map->coin_assets,
                        offsetX, offsetY, 16, 16,
                        dx, dy, TILE_SIZE, TILE_SIZE,
                        0);
                    break;

                case TROPHY:
                    if (slow_down_trophy >= 0) slow_down_trophy--;
                    else {
                        slow_down_trophy = 15;
                        if (trophy_animation_tick >= 7) trophy_animation_tick = 0;
                        trophy_animation_tick++;
                    }
                    offsetX = 32 * trophy_animation_tick;
                    offsetY = 0;
                    al_draw_scaled_bitmap(map->trophy_assets,
                        offsetX, offsetY, 32, 32,
                        dx, dy, TILE_SIZE, TILE_SIZE,
                        0);
                    break;


                case POTION:
                    al_draw_scaled_bitmap(map->potion_assets,
                        0, 0, 32, 32,
                        dx, dy, TILE_SIZE, TILE_SIZE,
                        0);
                    break;
                case GRAVE:
                    al_draw_scaled_bitmap(map->grave_assets,
                        96, 64, 32, 32,
                        dx, dy, TILE_SIZE, TILE_SIZE,
                        0);
                    break;
                case INVIS_A:
                    al_draw_scaled_bitmap(map->assets,
                        offset_asset.x, offset_asset.y, 16, 16,
                        dx, dy, TILE_SIZE, TILE_SIZE,
                        0);
                    break;

                default:
                    break;
            }
        #ifdef DRAW_HITBOX
            al_draw_rectangle(
                dx, dy, dx + TILE_SIZE, dy + TILE_SIZE,
                al_map_rgb(0, 255, 0), 1
            );
        #endif
        }
    }
}

void update_map(Map * map, Point player_coord, int* total_coins){
    /*
        Hint: To check if it's collide with object in map, you can use tile_collision function
        e.g. to update the coins if you touch it
    */
    int left = player_coord.x / TILE_SIZE;
    int top = player_coord.y / TILE_SIZE;
    int right = (player_coord.x + TILE_SIZE - 1) / TILE_SIZE;
    int bottom = (player_coord.y + TILE_SIZE - 1) / TILE_SIZE;

    //COINS
    if (map->map[top][left] == COIN && map->coin_stat[top][left] == APPEAR) {
        al_play_sample(map->coin_audio, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->coin_stat[top][left] = DISAPPEARING;
        score += 100;
        (*total_coins) += 50;
    }
    else if (map->map[top][right] == COIN && map->coin_stat[top][right] == APPEAR) {
        al_play_sample(map->coin_audio, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->coin_stat[top][right] = DISAPPEARING;
        score += 100;
        (*total_coins) += 50;
    }
    else if (map->map[bottom][left] == COIN && map->coin_stat[bottom][left] == APPEAR) {
        al_play_sample(map->coin_audio, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->coin_stat[bottom][left] = DISAPPEARING;
        score += 100;
        (*total_coins) += 50;
    }
    else if (map->map[bottom][right] == COIN && map->coin_stat[bottom][right] == APPEAR) {
        al_play_sample(map->coin_audio, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->coin_stat[bottom][right] = DISAPPEARING;
        score += 100;
        (*total_coins) += 50;
    }

    //TROPHY
    if (map->map[top][left] == TROPHY) {
        al_play_sample(trophySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[top][left] = FLOOR;
        score += 1000;
        (*total_coins) += 100;
        victory = 1;
    }
    else if (map->map[top][right] == TROPHY) {
        al_play_sample(trophySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[top][right] = FLOOR;
        (*total_coins) += 100;
        victory = 1;
    }
    else if (map->map[bottom][left] == TROPHY) {
        al_play_sample(trophySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[bottom][left] = FLOOR;
        score += 1000;
        (*total_coins) += 100;
        victory = 1;
    }
    else if (map->map[bottom][right] == TROPHY) {
        al_play_sample(trophySound, SFX_VOLUME, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[bottom][right] = FLOOR;
        score += 1000;
        (*total_coins) += 100;
        victory = 1;
    }

    //HEALING
    if (map->map[top][left] == POTION) {
        al_play_sample(map->potion_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[top][left] = FLOOR;
        score += 100;
        currentHealth += 10;
}
    else if (map->map[top][right] == POTION) {
        al_play_sample(map->potion_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[top][right] = FLOOR;
        score += 100;
        currentHealth += 10;
    }
    else if (map->map[bottom][left] == POTION) {
        al_play_sample(map->potion_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[bottom][left] = FLOOR;
        score += 100;
        currentHealth += 10;
    }
    else if (map->map[bottom][right] == POTION) {
        al_play_sample(map->potion_audio, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
        map->map[bottom][right] = FLOOR;
        score += 100;
        currentHealth += 10;
    }

    //INVIS_A
    if (map->map[top][left] == INVIS_A) {
        validBoss = 1;
    }
    else if (map->map[top][right] == INVIS_A) {
        validBoss = 1;
    }
    else if (map->map[bottom][left] == INVIS_A) {
        validBoss = 1;
    }
    else if (map->map[bottom][right] == INVIS_A) {
        validBoss = 1;
    }

    if (map->map[top][left] == GRAVE) {
        validSubmit = 1;
    }
    else if (map->map[top][right] == GRAVE) {
        validSubmit = 1;
    }
    else if (map->map[bottom][left] == GRAVE) {
        validSubmit = 1;
    }
    else if (map->map[bottom][right] == GRAVE) {
        validSubmit = 1;
    }
}

void destroy_map(Map * map){
    for(int i = 0; i < map->row; i++){
        free(map->map[i]);
        free(map->offset_assets[i]);
    }
    free(map->map);
    free(map->offset_assets);

    al_destroy_bitmap(map->assets);
    al_destroy_bitmap(map->coin_assets);
    al_destroy_sample(map->coin_audio);
}

bool isWalkable(BLOCK_TYPE block){
    if(block == FLOOR ||  block == COIN || block == TROPHY || block == POTION || block == INVIS_A || block == GRAVE) return true;
    return false;
}

/*
    DON'T CHANGE CODE BELOW UNLESS YOU ARE UNDERSTAND WELL
    OR WANT TO CHANGE TO DIFFERENT ASSETS
 */
static bool isWall(Map * map, int i, int j);
//static bool isFloorHole(Map * map, int i, int j);
static bool isFloor(Map * map, int i, int j);
static bool isNothing(Map * map, int i, int j);

static Point get_floor_offset_assets(Map * map, int i, int j){
    bool up = isWall(map, i-1, j);
    bool left = isWall(map, i, j-1);
    bool right = isWall(map, i, j+1);
    bool top_left = isWall(map, i-1, j-1);
    bool top_right = isWall(map, i-1, j+1);
    
    if(up && left && right){
        return (Point){ offset * 12, offset * 3 };
    }
    if(up && left){
        return (Point){ offset * 11, 0 };
    }
    if(up && right){
        return (Point){ offset * 13, 0 };
    }
    if(left){
        if(top_left)
            return (Point){ offset * 11, offset * 1 };
        else
            return (Point){ offset * 15, offset * 1 };
        
    }
    if(right){
        if(top_right)
            return (Point){ offset * 13, offset * 1 };
        else
            return (Point){ offset * 14, offset * 1 };
    }
    if(up){
        return (Point){ offset * 12, 0 };
    }
    if(top_left){
        return (Point){ offset * 11, offset * 3 };
    }
    if(top_right){
        return (Point){ offset * 13, offset * 3 };
    }
    
    return (Point){12 * offset, 4 * offset};
}

// Calculate the offset from the source assets
static Point get_wall_offset_assets(Map * map, int i, int j){
    bool up = isWall(map, i-1, j);
    bool down = isWall(map, i+1, j);
    bool left = isWall(map, i, j-1);
    bool right = isWall(map, i, j+1);

    if(up && down && left && right){
        return (Point){ 3 * offset, 5 * offset };
    }
    if(up && down && right){
        bool left_floor = isFloor(map, i, j - 1);
        bool right_down = isWall(map, i + 1, j + 1);
        bool right_up = isWall(map, i - 1, j + 1);
        if (right_down && right_up)
            return (Point) { 2 * offset, 5 * offset };
        if (left_floor) {
            return (Point) { 1 * offset, 3 * offset };
        }
        else {
            return (Point) { 4 * offset, 5 * offset };
        }
    }
    if (up && down && left) {
        bool right_floor = isFloor(map, i, j + 1);
        bool left_down = isWall(map, i + 1, j - 1);
        bool left_up = isWall(map, i - 1, j - 1);
        if (left_down && left_up)
            return (Point) { 4 * offset, 5 * offset };
        if (right_floor) {
            return (Point) { 1 * offset, 3 * offset };
        }
        else {
            return (Point) { 2 * offset, 5 * offset };
        }
    }
    if(down && right && left){
        bool down_right_wall = isWall(map, i + 1, j + 1);
        bool down_left_wall = isWall(map, i + 1, j - 1);
        bool down_right = isFloor(map, i+1, j+1);
        bool down_left = isFloor(map, i+1, j-1);
        if(down_right_wall && down_left_wall)
            return (Point) { 3 * offset, 4 * offset };
        if((down_right ^ down_left) == 0)
            return (Point){ 8 * offset, 5 * offset };
        if(down_right)
            return (Point){ 4 * offset, 4 * offset };
        if(down_left)
            return (Point){ 2 * offset, 4 * offset };
    }
    if(left && right){
        if(isFloor(map, i+1, j))
            return (Point){ 7 * offset, 5 * offset};
        else
            return (Point){ 7 * offset, 7 * offset};
    }
    if(down && up){
        bool left_ = isFloor(map, i, j-1);
        bool right_ = isFloor(map, i, j+1);
        if((left_ ^ right_) == 0)
            return (Point){ 1 * offset, 3 * offset};
        if(left_)
            return (Point){ 2 * offset, 5 * offset};
        return (Point){ 4 * offset, 5 * offset};
    }
    if(down && right){
        if(isFloor(map, i+1, j+1))
            return (Point){ 4 * offset, 5 * offset };
        else
            return (Point){ 2 * offset, 4 * offset };
    }
    if(down && left){
        if (isFloor(map, i, j + 1) && isFloor(map, i + 1, j - 1))
            return (Point) { 1 * offset, 2 * offset };
        else if(isFloor(map, i+1, j-1))
            return (Point){ 2 * offset, 5 * offset };
        else
            return (Point){ 4 * offset, 4 * offset};
    }
    if(up && right){
        if(isFloor(map, i+1, j))
            return (Point){ 2 * offset, 6 * offset};
        else
            return (Point){ 5 * offset, 6 * offset};
    }
    if(up && left){
        if(isFloor(map, i+1, j))
            return (Point){ 4 * offset, 6 * offset};
        else
            return (Point){ 6 * offset, 6 * offset};
    }
    if(left || right){
        if(isFloor(map, i+1, j))
            return (Point){ 7 * offset, 5 * offset};
        else
            return (Point){ 7 * offset, 7 * offset};
    }
    if(down){
        return (Point){ 1 * offset, 2 * offset};
    }
    if(up){
        return (Point){ 1 * offset, 4 * offset};
    }
    
    return (Point){ 0, 0 };
}

static Point get_hole_offset_assets(Map * map, int i, int j){
    bool up = isNothing(map, i-1, j);
    bool U_Floor = isFloor(map, i-1, j);
    
    if(up){
        return (Point){ 0, 0 };
    }
    if(U_Floor){
        bool UL = isFloor(map, i-1, j-1);
        bool UR = isFloor(map, i-1, j+1);
        if(UL && UR) return (Point){ offset * 13, offset * 11 };
        if(UL) return (Point){ offset * 14, offset * 11 };
        if(UR) return (Point){ offset * 12, offset * 11 };
        return (Point){ offset * 10, offset * 12 };
    }
    return (Point){ 0, 0 };
}

static Point get_nothing_offset_assets(Map * map, int i, int j){
    bool U_Floor = isFloor(map, i-1, j);
    if(U_Floor){
        bool UL = isFloor(map, i-1, j-1);
        bool UR = isFloor(map, i-1, j+1);
        if(UL && UR) return (Point){ offset * 13, offset * 11 };
        if(UL) return (Point){ offset * 14, offset * 11 };
        if(UR) return (Point){ offset * 12, offset * 11 };
        return (Point){ offset * 10, offset * 12 };
    }
    return (Point){ 0, 0 };
}

static void get_map_offset(Map * map){
    // Calculate once to use it later on when draw() function called
    for(int i = 0; i < map->row; i++){
        for(int j = 0; j < map->col; j++){
            switch(map->map[i][j]){
                case WALL:
                    map->offset_assets[i][j] = get_wall_offset_assets(map, i, j);
                    break;
                case FLOOR:
                case TROPHY:
                case POTION:
                case INVIS_A:
                case GRAVE:
                case COIN:
                    map->offset_assets[i][j] = get_floor_offset_assets(map, i, j);
                    break;

                case HOLE:
                    map->offset_assets[i][j] = get_hole_offset_assets(map, i, j);
                    break;

                case NOTHING:
                default:
                    map->offset_assets[i][j] = (Point){ 0, 0 };
                    break;
            }
        }
    }
}

static bool isWall(Map * map, int i, int j){
    if(i < 0 || j < 0 || i >= map->row || j >= map->col) return false;
    if(map->map[i][j] == WALL) return true;
    return false;
}

static bool isFloor(Map * map, int i, int j){
    if(i < 0 || j < 0 || i >= map->row || j >= map->col) return false;
    if(map->map[i][j] == FLOOR) return true;
    return false;
}

static bool isNothing(Map * map, int i, int j){
    if(i < 0 || j < 0 || i >= map->row || j >= map->col) return true;
    if(map->map[i][j] == NOTHING || map->map[i][j] == HOLE) return true;
    return false;
}

/*
    Collision
 */
static bool tile_collision(Point player, Point tile_coord){
    
    if (player.x < tile_coord.x + TILE_SIZE &&
        player.x + TILE_SIZE > tile_coord.x &&
        player.y < tile_coord.y + TILE_SIZE &&
        player.y + TILE_SIZE > tile_coord.y) {
            return true; // Rectangles collide
    } else {
        return false; // Rectangles do not collide
    }
}
