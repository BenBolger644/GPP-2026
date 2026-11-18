#include "game.h"

// Helper function to initialise an NPC based on index
static void NPCFactory(NPC *npc, int typeIndex)
{
	switch (typeIndex) // CIRCLE, AABB, CAPSULE
	{
	case 0:
		npc->type = CIRCLE;
		npc->collider.circle.p = c2V(200.0f, 200.0f); // Position
		npc->collider.circle.r = 30.0f;				  // Radius
		npc->color = BLUE;
		break;

	case 1:
		npc->type = AABB;
		npc->collider.aabb.min = c2V(300, 150); // Top-left corner
		npc->collider.aabb.max = c2V(350, 230); // Bottom-right corner
		npc->color = BLUE;
		break;

	case 2:
		npc->type = CAPSULE;
		npc->collider.capsule.a = c2V(500.0f, 100.0f); // Endpoint A
		npc->collider.capsule.b = c2V(700.0f, 400.0f); // Endpoint B
		npc->collider.capsule.r = 3.0f;				   // Set to 1.0f for a thin line
		npc->color = BLUE;
		break;
	}

	npc->isColliding = false; // Initialise collision status
}

// Helper function to Draw an NPC
static void DrawNPC(const NPC *npc)
{
	switch (npc->type)
	{
	case CIRCLE:
		// Draw the circle
		DrawCircle(
			npc->collider.circle.p.x, // X position
			npc->collider.circle.p.y, // Y position
			npc->collider.circle.r,	  // Radius
			npc->color				  // Color
		);
		break;
	case AABB:
		// Draw the AABB rectangle
		DrawRectangle(
			(int)npc->collider.aabb.min.x,								// X position
			(int)npc->collider.aabb.min.y,								// Y position
			(int)(npc->collider.aabb.max.x - npc->collider.aabb.min.x), // Width
			(int)(npc->collider.aabb.max.y - npc->collider.aabb.min.y), // Height
			npc->color													// Color
		);
		break;
	case CAPSULE:
		// Draw the line (Capsule)
		DrawLineEx(
			(Vector2){npc->collider.capsule.a.x, npc->collider.capsule.a.y}, // Start position
			(Vector2){npc->collider.capsule.b.x, npc->collider.capsule.b.y}, // End position
			npc->collider.capsule.r,										 // Thickness
			npc->color														 // Color
		);
		// Draw End Cap A
		DrawCircleV(
			(Vector2){npc->collider.capsule.a.x, npc->collider.capsule.a.y}, // Center
			npc->collider.capsule.r,										 // Radius
			npc->color														 // Color
		);

		// Draw End Cap B
		DrawCircleV(
			(Vector2){npc->collider.capsule.b.x, npc->collider.capsule.b.y}, // Center
			npc->collider.capsule.r,										 // Radius
			npc->color														 // Color
		);																	 // Color

		break;
	}
}

// Initialise Game Data
void InitGame(GameData *data)
{
	TraceLog(LOG_INFO, "Game Initialising");

	data->points = 0; // Initialise points to zero

	data->collisionCounter = 0; // Initialise collision counter to zero
	data->message[0] = '\0';	// Initialise message to empty string

	data->lastRayDir = c2V(1.0f, 0.0f); // default facing direction is right

	// Initialise NPCs
	for (int i = 0; i < NUM_NPCS; i++)
		NPCFactory(&data->npcs[i], i); // Create NPC based on index

	// Initialise player circle
	data->player.circle.p = c2V(0, 0); // c2v position cute_c2 vector
	data->player.circle.r = 10.0f;	   // Player radius note float
	data->player.color = GREEN;		   // Player color

	// Load player texture
	data->player.texture = LoadTexture("resources/player.png");

	TraceLog(LOG_INFO, "Game Initialised");
}

// Update Game Data
void UpdateGame(GameData *data)
{
	// Player follows mouse position
	Vector2 mousePosition = GetMousePosition(); // raylib vector2

	// Update player position based on mouse
	data->player.circle.p = c2V(mousePosition.x, mousePosition.y);

	// fabsf = float absolute value (3.0f and 3.0 both mean 3.0f). This is because the mouseDeltax and mouseDeltay won't have f
	Vector2 mouseDelta = GetMouseDelta();
	if (fabsf(mouseDelta.x) > 0.001f || fabsf(mouseDelta.y) > 0.001f)
	{
		//c2Norm normalizes a vector (throws away the speed as we only want direction)
		// check above making sure that the vector is > 0.001f. Normalizing a zero length vector is undefined behaviour
		data->lastRayDir = c2Norm(c2V(mouseDelta.x, mouseDelta.y));
	}

	// build this frames ray, starts at the player and points in lastRayDir. 1000.0f is the travel distance. Smaller number means shorter raycast
	// guarantees the ray will reach across the screen
	data->aimRay = (c2Ray){data->player.circle.p, data->lastRayDir, 1000.0f};

	// resets the rayHitDistance back to the rays full length at the start of each frame, then it checks if it hit an npc below
	data->rayHitDistance = data->aimRay.t;

	data->rayHitSomething = false;
	data->rayHitNpcIndex = -1; // -1 (no npc hit yet in the index)

	bool collisionDetected = false; // Flag to track if any collision occurs

	// Check for collisions with all NPCs
	// loop through NPCs
	for (int i = 0; i < NUM_NPCS; i++)
	{

		// npc is a pointer to the npc in the array and not a copy
		// we use -> rather than . dereferenvces that pointer to reach the actual fields.
		// any changes we make here affect the real NPC in data->NPCS and not a copy
		NPC *npc = &data->npcs[i];

		bool collision = false; // Track collision for NPC

		switch (npc->type)
		{
		case CIRCLE:
			// Circle vs Circle collision (cute_c2 built-in)
			collision = c2CircletoCircle(npc->collider.circle, data->player.circle);
			if (collision)
			{
				// manifold basically explains the detailed how of a collision
				c2CircletoCircleManifold(data->player.circle, npc->collider.circle, &npc->manifold);

				// Response to circle to circle collisions
				if (npc->manifold.count > 0)
				{
					float depth = npc->manifold.depths[0];
					// Does not allow the player to penetrate the circle
					// data->player.circle.p = c2Sub(data->player.circle.p, c2Mulvs(npc->manifold.n, depth * PUSHBACK_RATIO));
					// Player is mouse, so move NPC

					// .n is a unit vector that points from the FIRSt arguements shape towards the second
					// .depths[] is how far the shapes overlap in pixels
					// .count is how many contact points were found. cute2 does this for us

					// The players position above is overwritten from the mouse position at the top of this function so the npc is instead pushed away from
					// the player using c2Mulvs. c2Mulvs scaled the normal vector by (depth * PUSHBACK_RATIO) PUSHBACK_RATIO is in constants.h
					// this controls how much of the overlap is corrected each frame and it gives it that smooth feeling
					// c2Add moves the npc along the path out of the players way
					npc->collider.circle.p = c2Add(npc->collider.circle.p, c2Mulvs(npc->manifold.n, depth*PUSHBACK_RATIO));
				}
			}
			break;

		case AABB:
			// Circle vs AABB collision (cute_c2 built-in)
			collision = c2CircletoAABB(data->player.circle, npc->collider.aabb);
			if (collision)
			{
				c2Manifold m = {0}; // previously forgot to initialize these by default until I read the conventions.md
				c2CircletoAABBManifold(data->player.circle, npc->collider.aabb, &m);
				if (m.count > 0)
				{
					c2v push = c2Mulvs(m.n, m.depths[0]*PUSHBACK_RATIO);
					// AABB has no one position so we move both corners at the same time by the same amount
					// so the width and height dont change
					npc->collider.aabb.min = c2Add(npc->collider.aabb.min, push);
					npc->collider.aabb.max = c2Add(npc->collider.aabb.max, push);
				}
			}
			break;

		case CAPSULE:
			// Circle vs Capsule collision (cute_c2 built-in)
			collision = c2CircletoCapsule(data->player.circle, npc->collider.capsule);
			if (collision)
			{
				c2Manifold m = {0}; // same with this one as the local variable of the same type and function above.
				c2CircletoCapsuleManifold(data->player.circle, npc->collider.capsule, &m);
				if (m.count > 0)
				{
					// the same as AABB is done here as a capsule has two endpoints, they both move the same time and the same amount
					c2v push = c2Mulvs(m.n, m.depths[0]*PUSHBACK_RATIO);
					npc->collider.capsule.a = c2Add(npc->collider.capsule.a, push);
					npc->collider.capsule.b = c2Add(npc->collider.capsule.b, push);
				}
			}
			break;
		}

		// decides the color of the npc based on if it detects collision or not. Red = No, Blue = Yes
		npc->color = (collision) ? RED : BLUE;

		c2Raycast rayHit = {0}; // default is 0 so its initialized
		bool hitThisNpc = false; // default the bool to false too

		// this switch tests if the ray crosses the shape
		switch (npc->type)
		{
			case CIRCLE: 
				hitThisNpc = c2RaytoCircle(data->aimRay, npc->collider.circle, &rayHit); break;
			case AABB:
				hitThisNpc = c2RaytoAABB(data->aimRay, npc->collider.aabb, &rayHit); break;
			case CAPSULE:
				hitThisNpc = c2RaytoCapsule(data->aimRay, npc->collider.capsule, &rayHit); break;
		}

		// rayHit.t is the distance along the ray where it hit the npc as a length
		// this is used for if two shapes are in the path of the ray, rayHitDistance will hold the closest object
		// this does not seem to be working completely perfectly however as from my testing, sometimes two shapes change colour
		if (hitThisNpc && rayHit.t < data->rayHitDistance)
		{
			data->rayHitDistance = rayHit.t;
			data->rayHitSomething = true;
			data->rayHitNpcIndex = i;
		}

		// if the ray is pointing at a shape, colour it purple, I wanted it distint enough from the rest of the colours
		if (data->rayHitSomething && data->rayHitNpcIndex == i && !collision)
		{
			npc->color = PURPLE;
		}

		// Update collision counter only on new collision event
		if (collision && !npc->isColliding)
		{
			data->collisionCounter++; // one event per NPC contact start

			// Example: Update points add game logic here
			data->points += 10; // Increment points as an example
		}

		// Update collision
		npc->isColliding = collision; // Update NPC collision status

		// If a collision is detected with this NPC, set the overall flag
		collisionDetected |= collision;
	}

	// Change player color on collision
	if (collisionDetected)
	{
		// Collision detected between player circle and NPC circle
		data->player.color = RED; // Change player color on collision
	}
	else
	{
		data->player.color = GREEN; // Reset player color if no collision
	}

	// Update collision status message after checking all NPCs
	snprintf(data->message, sizeof(data->message), "Counter : %d Collision : %s", data->collisionCounter, (collisionDetected ? "Collision" : "All Safe"));
}

// Draw Game Data
void DrawGame(const GameData *data)
{
	// Points display
	char points[80]; // Increased buffer size to prevent overflow
	snprintf(points, sizeof(points), "Points : %d", data->points);
	DrawText(points, 190, 40, 20, DARKBLUE);

	// Draw NPCs
	for (int i = 0; i < NUM_NPCS; i++)
		DrawNPC(&data->npcs[i]);

	// Draw Player Texture (centred on circle)
	DrawTexture(data->player.texture,											  // Player Texture
				(int)(data->player.circle.p.x - data->player.texture.width / 2),  // X Center texture on circle
				(int)(data->player.circle.p.y - data->player.texture.height / 2), // Y Center texture on circle
				WHITE															  // Tint color
	);

	// Player draw over NPCs note Draw Last | Draws on Top | Draw Order
	DrawCircle((int)(data->player.circle.p.x), // X position
			   (int)(data->player.circle.p.y), // Y position
			   (int)(data->player.circle.r),   // Radius
			   data->player.color			   // Color
	);										   // Draw Player


	// Draw the aim ray
	// c2Impact uses the ray and the distance to turn it into an actual x, y point.
	c2v rayEnd = c2Impact(data->aimRay, data->rayHitDistance);

	// rayHitDistance either holds the full length of the ray(nothing was hit so 1000.0f)
	// or if its a shorter distance, then something was hit
	// this draws the ray. This is put in update rather than draw as it changes so frequently, i felt it better suited
	DrawLineEx(
		(Vector2){ data->aimRay.p.x, data->aimRay.p.y},
		(Vector2){rayEnd.x, rayEnd.y},
		2.0f,
		YELLOW
	);

	// this marks the point with a small purple dot if the ray actually hits something
	// this could have also worked by doing if (rayHitDistance < 1000.0f) but I just used the bool from earlier
	if (data->rayHitSomething)
	{
		DrawCircleV((Vector2){ rayEnd.x, rayEnd.y}, 4, PURPLE);
	}

	// Draw Collision Message
	int textWidth = MeasureText(data->message, 20);

	// Center the text at the bottom of the screen
	int xPosition = (SCREEN_WIDTH - textWidth)/2;
	int yPosition = SCREEN_HEIGHT - 40; // 20 for font 20 Margin
	DrawText(data->message, xPosition, yPosition, 20, LIGHTGRAY);
}

// Close Game and free resources
void CloseGame(GameData *data)
{
	// Uload player texture
	UnloadTexture(data->player.texture);

	// Free up and resources
	free(data); // Free the allocated memory for GameData

	TraceLog(LOG_INFO, "Game Closed");
}
