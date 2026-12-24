vmath_utils

A lightweight Defold native extension providing fast, zero-allocation in-place vector3 and game object motion helpers.

It complements vmath and xmath by fusing common per-frame operations (such as semi-implicit Euler gravity, position integration, and dmGameObject::SetPosition) into single Lua-to-C++ calls.

Installation

Add this dependency URL to your game.project file under Project → Dependencies:

https://github.com/alfowler1976/vmath_utils/archive/refs/tags/master.zip


Then run Project → Fetch Libraries.

Once fetched, the vmath_utils module and its .script_api autocomplete are available automatically—no require() is needed.

Note: For LuaLS type checking and hover docs, copy vmath_utils/api/vmath_utils.lua into your project's annotations folder or point your .luarc.json workspace.library array to it.

Functions

All functions mutate vectors in place and return nothing.

vmath_utils.zero_vector3(v)

Sets x, y, and z of a vector3 to 0.0 in place.

v (vector3): Vector to zero out.

local zero_vector3 = vmath_utils.zero_vector3
zero_vector3(self.correction)


vmath_utils.update_position_with_velocity(position, velocity, dt)

Updates position in place by adding velocity * dt. Pure math helper—does not move any game object.

position (vector3): Position vector to mutate in place.

velocity (vector3): Velocity vector (not mutated).

dt (number): Delta time in seconds.

vmath_utils.update_position_with_velocity(self.position, self.velocity, dt)
go.set_position(self.position)


vmath_utils.update_go_position_with_velocity(position, velocity, dt)

Updates position in place by adding velocity * dt and applies the new position to the calling script's game object via dmGameObject::SetPosition.

Note: Must be called from a .script context (or a callback/module invoked by one). Calling it from a GUI script, render script, or module load time will raise an error.

position (vector3): Position vector to mutate in place.

velocity (vector3): Velocity vector (not mutated).

dt (number): Delta time in seconds.

local update_go_pos = vmath_utils.update_go_position_with_velocity

function update(self, dt)
	update_go_pos(self.position, self.velocity, dt)
end


vmath_utils.update_position_and_velocity_with_gravity(position, velocity, gravity, dt)

Subtracts gravity * dt from velocity.y (semi-implicit Euler), then updates position in place using the updated velocity. Pure math helper—does not move any game object.

position (vector3): Position vector to mutate in place.

velocity (vector3): Velocity vector to mutate in place (velocity.y is updated).

gravity (number): Downward acceleration subtracted from velocity.y (e.g., 600).

dt (number): Delta time in seconds.

vmath_utils.update_position_and_velocity_with_gravity(self.position, self.velocity, 600, dt)
go.set_position(self.position)


vmath_utils.update_go_position_and_velocity_with_gravity(position, velocity, gravity, dt)

Subtracts gravity * dt from velocity.y (semi-implicit Euler), updates position in place using the updated velocity, and applies the new position to the calling script's game object via dmGameObject::SetPosition.

Note: Must be called from a .script context.

position (vector3): Position vector to mutate in place.

velocity (vector3): Velocity vector to mutate in place (velocity.y is updated).

gravity (number): Downward acceleration subtracted from velocity.y (e.g., 600).

dt (number): Delta time in seconds.

local update_go_gravity = vmath_utils.update_go_position_and_velocity_with_gravity
local zero_vector3 = vmath_utils.zero_vector3
local GRAVITY = 600

function update(self, dt)
	update_go_gravity(self.position, self.velocity, GRAVITY, dt)
	zero_vector3(self.correction)
end


Notes

Performance tip: Cache the functions as local upvalues at the top of your script (e.g., local zero_vector3 = vmath_utils.zero_vector3) to avoid table lookups inside update().

Aliasing safety: The C++ helpers copy inputs into local floats before writing results, so passing the same vector3 for multiple arguments is safe.

Gravity convention: A positive gravity value accelerates downward (-Y). Pass a negative value to accelerate upward.

Platform support: Uses only standard Defold dmsdk APIs and builds for desktop, mobile, and HTML5.
