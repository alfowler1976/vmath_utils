---@meta

---Fast in-place vector3 and game object motion helpers.
---@class vmath_utils
vmath_utils = {}

---Sets x, y, and z of a vector3 to 0 in place.
---@param v vector3 Vector3 to zero out in place.
function vmath_utils.zero_vector3(v) end

---Updates position in place by adding velocity * dt.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 (not mutated).
---@param dt number Delta time in seconds.
function vmath_utils.update_position_with_velocity(position, velocity, dt) end

---Updates position in place by adding velocity * dt and sets the calling
---script's game object position. Must be called from a .script context.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 (not mutated).
---@param dt number Delta time in seconds.
function vmath_utils.update_go_position_with_velocity(position, velocity, dt) end

---Subtracts gravity * dt from velocity.y (semi-implicit Euler), then updates
---position in place using the updated velocity.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param gravity number Downward acceleration subtracted from velocity.y.
---@param dt number Delta time in seconds.
function vmath_utils.update_position_and_velocity_with_gravity(position, velocity, gravity, dt) end

---Subtracts gravity * dt from velocity.y (semi-implicit Euler), updates
---position in place, and sets the calling script's game object position.
---Must be called from a .script context.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param gravity number Downward acceleration subtracted from velocity.y.
---@param dt number Delta time in seconds.
function vmath_utils.update_go_position_and_velocity_with_gravity(position, velocity, gravity, dt) end

---Projects correction onto normal and, if distance minus projection is greater
---than 0, pushes both correction and position out in place.
---@param position vector3 Position vector3 to mutate in place.
---@param correction vector3 Accumulated frame correction vector3 to mutate in place.
---@param normal vector3 Contact normal vector3 (not mutated).
---@param distance number Contact penetration distance.
function vmath_utils.apply_collision_correction(position, correction, normal, distance) end

---Projects correction onto normal and, if distance minus projection is greater
---than 0, pushes correction and position out in place and sets the calling
---script's game object position. Must be called from a .script context.
---@param position vector3 Position vector3 to mutate in place.
---@param correction vector3 Accumulated frame correction vector3 to mutate in place.
---@param normal vector3 Contact normal vector3 (not mutated).
---@param distance number Contact penetration distance.
function vmath_utils.apply_go_collision_correction(position, correction, normal, distance) end

---Projects correction onto normal and, if distance minus projection is greater
---than 0, pushes correction out in place and updates the calling script's game
---object position directly. Must be called from a .script context.
---@param correction vector3 Accumulated frame correction vector3 to mutate in place.
---@param normal vector3 Contact normal vector3 (not mutated).
---@param distance number Contact penetration distance.
function vmath_utils.apply_go_collision_correction_auto(correction, normal, distance) end