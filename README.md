

## vmath_utils

A lightweight Defold native extension providing fast, zero-allocation in-place vector3 and game object motion helpers.

It complements vmath and xmath by fusing common per-frame operations into single Lua-to-C++ calls.

## Installation

Add this dependency URL to your game.project file under Project → Dependencies:

https://github.com/alfowler1976/vmath_utils/archive/refs/tags/master.zip


Then run Project → Fetch Libraries.


## Functions

All functions mutate vectors in place and return nothing.

### vmath_utils.zero_vector3(v)

Sets x, y, and z of a vector3 to 0.0 in place.

v (vector3): Vector to zero out.



### vmath_utils.update_position_with_velocity(position, velocity, dt)

Updates position in place by adding velocity * dt. Pure math helper—does not move any game object.

 - position (vector3): Position vector to mutate in place.
  - velocity (vector3): Velocity vector (not mutated).
  - dt (number): Delta time in seconds.

#### Example
```lua
    vmath_utils.update_position_with_velocity(self.position, self.velocity, dt)
    go.set_position(self.position)
```

### vmath_utils.update_go_position_with_velocity(position, velocity, dt)

Updates position in place by adding velocity * dt and applies the new position to the calling script's game object via dmGameObject::SetPosition.

Note: Must be called from a .script context (or a callback/module invoked by one). Calling it from a GUI script, render script, or module load time will raise an error.

- position (vector3): Position vector to mutate in place.
- velocity (vector3): Velocity vector (not mutated).
- dt (number): Delta time in seconds.

#### Example

```lua
    local update_go_pos = vmath_utils.update_go_position_with_velocity
    
    function update(self, dt)
    	vmath_utils.update_go_position_with_velocity(self.position, self.velocity, dt)
    end
 ```


### vmath_utils.update_position_and_velocity_with_gravity(position, velocity, gravity, dt)

Subtracts gravity * dt from velocity.y, then updates position in place using the updated velocity. Pure math helper—does not move any game object.

- position (vector3): Position vector to mutate in place.
- velocity (vector3): Velocity vector to mutate in place (velocity.y is updated).
- gravity (number): Downward acceleration subtracted from velocity.y (e.g., 600).
- dt (number): Delta time in seconds.

#### Example:

```lua
   vmath_utils.update_position_and_velocity_with_gravity(self.position, self.velocity, 600, dt)
    go.set_position(self.position)
```

### vmath_utils.update_go_position_and_velocity_with_gravity(position, velocity, gravity, dt)

Subtracts gravity * dt from velocity.y (semi-implicit Euler), updates position in place using the updated velocity, and applies the new position to the calling script's game object via dmGameObject::SetPosition.

Note: Must be called from a .script context.

- position (vector3): Position vector to mutate in place.
- velocity (vector3): Velocity vector to mutate in place (velocity.y is updated).
- gravity (number): Downward acceleration subtracted from velocity.y (e.g., 600).
- dt (number): Delta time in seconds.

#### Example
```lua
    function update(self, dt)
    	 vmath_utils.update_go_position_and_velocity_with_gravity(self.position, self.velocity, 600, dt)
    	zero_vector3(self.correction)
    end
```

### `vmath_utils.update_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y)`

Subtracts `gravity * dt` from `velocity.y`, clamps `velocity.y` to `[min_y, max_y]`, and then updates `position` in place by adding `velocity * dt` (semi-implicit Euler).

**Parameters**

- `position` (`vector3`) — Position vector, mutated in place.
- `velocity` (`vector3`) — Velocity vector, mutated in place.
- `gravity` (`number`) — Downward acceleration subtracted from `velocity.y`.
- `dt` (`number`) — Delta time in seconds.
- `min_y` (`number`) — Minimum allowed `velocity.y`.
- `max_y` (`number`) — Maximum allowed `velocity.y`.

**Example**

```lua
local update_gravity_clamped = vmath_utils.update_position_and_velocity_with_gravity_clamped

function update(self, dt)
	update_gravity_clamped(self.position, self.velocity, 700, dt, -300, 300)
	go.set_position(self.position)
end
```

### `vmath_utils.update_go_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y)`

Same as `update_position_and_velocity_with_gravity_clamped`, and also sets the calling script's game object position directly via `dmGameObject::SetPosition()`.

Must be called from a `.script` context.

**Parameters**

- `position` (`vector3`) — Position vector, mutated in place.
- `velocity` (`vector3`) — Velocity vector, mutated in place.
- `gravity` (`number`) — Downward acceleration subtracted from `velocity.y`.
- `dt` (`number`) — Delta time in seconds.
- `min_y` (`number`) — Minimum allowed `velocity.y`.
- `max_y` (`number`) — Maximum allowed `velocity.y`.

**Example**

```lua
local update_go_gravity_clamped = vmath_utils.update_go_position_and_velocity_with_gravity_clamped

function update(self, dt)
	local max_vy = self.bLanded and 300 or 200
	update_go_gravity_clamped(self.position, self.velocity, 700, dt, -max_vy, max_vy)
end
```

### `vmath_utils.apply_collision_correction(position, correction, normal, distance)`

Projects `correction` onto `normal` and calculates `remaining = distance - proj`. If `remaining > 0`, it pushes both `correction` and `position` out along `normal * remaining` in place. Pure math helper—does not move any game object.

-  position (vector3): Position vector to mutate in place.
-   correction (vector3): Accumulated frame correction vector to mutate in place.
-   normal** (vector3): Contact normal vector (not mutated).
-   distance (number): Contact penetration distance.
    

#### Example
```lua
    vmath_utils.apply_collision_correction(self.position, self.correction, message.normal, message.distance)
    go.set_position(self.position)
```

### `vmath_utils.apply_go_collision_correction(position, correction, normal, distance)`

Same as `apply_collision_correction`, **and** applies the new position to the calling script's game object via `dmGameObject::SetPosition` when `remaining > 0`.

> **Note:** Must be called from a `.script` context.

-   position (vector3): Position vector to mutate in place.
-   correction (vector3): Accumulated frame correction vector to mutate in place.    
-   normal (vector3): Contact normal vector (not mutated).
-   distance (number): Contact penetration distance.
    

#### Example

```lua
    local apply_go_collision_correction = vmath_utils.apply_go_collision_correction
    
    function on_message(self, message_id, message, sender)
    	if message_id == hash("contact_point_response") then
    		apply_go_collision_correction(self.position, self.correction, message.normal, message.distance)
    		...
    	end
    end
```

###  vmath_utils.apply_go_collision_correction_auto(correction, normal, distance) 
Projects `correction` onto `normal`. If `distance - proj > 0`, it pushes `correction` out in place, reads the calling script's game object position in C++ via `dmGameObject::GetPosition()`, adds the offset, and writes it back with `dmGameObject::SetPosition()`. Both the position read and write are skipped when no push-out is needed (`distance - proj <= 0`). 
> **Note:** Must be called from a `.script` context.

 - correction (vector3) -  Accumulated frame correction vector, mutated in place. 
 - normal (vector3) - Contact normal vector (not mutated). 
 - distance (number) — Contact penetration distance. 
 
**Note**

Do not use this if you are caching the position (e.g. `self.position`), as it will desync the cached value—use `apply_go_collision_correction` instead.

### `vmath_utils.bounce_velocity(velocity, normal, bounce_factor)`

Computes `dot = dot(velocity, normal)`. If `dot < 0`, mutates `velocity` in place using `velocity - normal * (2 * dot * bounce_factor)`.

- `velocity` (`vector3`) — Velocity vector, mutated in place.
- `normal` (`vector3`) — Unit contact normal vector (not mutated).
- `bounce_factor` (`number`) — Response multiplier (`0.0` = no change, `0.5` = slide, `1.0` = full reflection).

**Example**

```lua
-- Inside contact response handling:
vmath_utils.bounce_velocity(self.velocity, normal, BOUNCE_FACTOR)
```

### `vmath_utils.slide_velocity(velocity, normal)`

Computes `proj = dot(velocity, normal)`. If `proj < 0`, mutates `velocity` in place using `velocity - proj * normal` to remove the component moving into the surface.

**Parameters**

- `velocity` (`vector3`) — Velocity vector, mutated in place.
- `normal` (`vector3`) — Unit contact normal vector (not mutated).

**Example**

```lua
local slide_velocity = vmath_utils.slide_velocity

-- Inside contact response handling:
slide_velocity(self.velocity, normal)
```

**Note**

Expects a normalized `normal` vector. Because it multiplies by `2 * bounce_factor`, this differs from standard restitution (`1 + e`) where `0` slides and `1` bounces.

### vmath_utils.velocity_to_quat(velocity [, offset_deg])

Computes the shortest-arc quaternion rotating `(0, 1, 0)` to align with `velocity`, with an optional local Z-axis offset in degrees for sprites whose artwork does not point straight up. Handles both 2D and 3D directions, uses an exact 180-degree Z-axis rotation `(0, 0, 1, 0)` when pointing straight down `(0, -1, 0)`, and returns the identity quaternion for zero-length vectors.

When `offset_deg` is `0` or omitted, the degree offset math (`sinf`/`cosf`) is skipped.

- `velocity` (`vector3`) — Velocity or direction vector (does not need to be normalized).
- `offset_deg` (`number`, optional) — Local Z rotation offset in degrees (`0` by default). Use the counter-clockwise degrees needed to turn your sprite upright: `0` (up), `90` (right), `-90` (left), `180` (down).

**Returns**

- `rotation` (`quat`) — Resulting rotation quaternion.

**Example**

```lua
local velocitytoquat = vmath_utils.velocitytoquat

-- Up-facing sprite
local rot = velocity_to_quat(velocity)
factory.create("#bullet_factory", position, rot, props)

-- Right-facing sprite
local rot_right = velocity_to_quat(velocity, 90)
factory.create("#missile_factory", position, rot_right, props)
```

### vmath_utils.set_go_rotation_from_velocity(velocity [, offset_deg])

Same math as `velocitytoquat`, applied directly to the calling script's game object via `dmGameObject::SetRotation()` with no Lua `quat` userdata allocation.

Must be called from a `.script` context.

- `velocity` (`vector3`) — Velocity or direction vector (does not need to be normalized).
- `offset_deg` (`number`, optional) — Local Z rotation offset in degrees (`0` by default).

**Example**

```lua
local set_go_rotation_from_velocity = vmath_utils.set_go_rotation_from_velocity

function update(self, dt)
	set_go_rotation_from_velocity(self.velocity, 90)
end
```

##  Notes

Performance tip: Cache the functions as local upvalues at the top of your script (e.g., local zero_vector3 = vmath_utils.zero_vector3) to avoid table lookups inside update().

Aliasing safety: The C++ helpers copy inputs into local floats before writing results, so passing the same vector3 for multiple arguments is safe.

Gravity convention: A positive gravity value accelerates downward (-Y). Pass a negative value to accelerate upward.

Platform support: Uses only standard Defold dmsdk APIs and builds for desktop, mobile, and HTML5.
