#ifndef CONSTANTS_H
#define CONSTANTS_H

// Screen dimensions
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

// FPS Target
#define TARGET_FPS 60

// Default Font Size
#define DEFAULT_FONT_SIZE 20

// Screen Position Y Axis DEFAULT
#define DEFAULT_TEXT_Y_AXIS 10

// Default Y Offset for Text
#define DEFAULT_TEXT_Y_OFFSET 30

// Default Player Size
#define DEFAULT_PLAYER_RADIUS 30

#define HEALTH_BAR_WIDTH 160 // width of the healthbar
#define HEALTH_BAR_HEIGHT 10 // height of the healthbar
#define HEALTH_BAR_Y_OFFSET -400 // Distance from the bottom of the character

// Sprites
#define MECH_SPRITE_PATH "resources/mech.png" // file for Mech Sprite
#define ALIEN_SPRITE_PATH "resources/alien.png" // file for Alien sprite
#define SPRITE_SCALE 5.0f // multiplier for the scale of sprites

// Environment
#define GROUND_Y (SCREEN_HEIGHT - 120) // defined for drawing the ground
#define SKY_COLOR SKYBLUE // Color of the sky
#define GROUND_COLOR DARKGREEN // Color of the grass

#define SWORD_DAMAGE 15 // damage of the basic sword attacks
#define MAGIC_DAMAGE 30 // damage of the magic attacks
#define SHIELD_BLOCK_RATIO 0.5f // the damage of the attack is halfed if the enemy is shielding

#define ATTACK_RADIUS 20 // the size of the attack hitbox
#define ACTION_DURATION 0.6f // the duration before the character goes back to idle


#define ALIEN_THINK_TIME 1.0f // So the aliens turn isn't instant, this makes it feel more like a genuine fight

#define SHIELD_BUBBLE_RADIUS 200 // the radius of the shield bubble around the player
#define BUBBLE_Y_OFFSET 60 // Y offset for the shield of alien and player

#endif // CONSTANTS_H