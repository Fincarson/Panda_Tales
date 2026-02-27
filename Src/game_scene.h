#ifndef game_scene_h
#define game_scene_h

#include "utility.h"

Scene create_game_scene(void);
extern int coins_obtained;
extern int maxHealth;
extern int currentHealth;
extern int victory;
extern int weaponDamage;
extern int damageResistance;
extern int bulletSpeed;
extern int LEVEL;
extern int validBoss;
extern int validBossDead;
extern int currentFireRate;
extern int sniperOwned;

extern int name_len;
extern char player_name[69];

extern int score;
extern int validSubmit;

extern int weaponEquip;

ALLEGRO_SAMPLE* lowHealthWarning;
ALLEGRO_SAMPLE* gunSwitch;
ALLEGRO_SAMPLE* screamSound;

#endif /* game_scene_h */