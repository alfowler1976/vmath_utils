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

---Mutates velocity in place along normal when moving into a surface (dot < 0)
---using `velocity - normal * (2 * dot * bounce_factor)`.
---Use `0.5` to slide or `1.0` for full reflection.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param normal vector3 Unit contact normal vector3 (not mutated).
---@param bounce_factor number Response multiplier (0.0 = no change, 0.5 = slide, 1.0 = full reflection).
function vmath_utils.bounce_velocity(velocity, normal, bounce_factor) end

---Computes the shortest-arc quaternion rotating (0, 1, 0) to align with
---velocity, with an optional local Z rotation offset in degrees.
---Returns identity for a zero-length vector.
---@param velocity vector3 Velocity or direction vector3 (does not need to be normalized).
---@param offset_deg? number Optional local Z offset in degrees (default 0). Use 90 for right-facing sprites, -90 for left, 180 for down.
---@return quat rotation Rotation quaternion.
function vmath_utils.velocity_to_quat(velocity, offset_deg) end

---Computes the shortest-arc quaternion rotating (0, 1, 0) to align with
---velocity (with an optional local Z degree offset) and sets the calling
---script's game object rotation. Must be called from a .script context.
---@param velocity vector3 Velocity or direction vector3 (does not need to be normalized).
---@param offset_deg? number Optional local Z offset in degrees (default 0). Use 90 for right-facing sprites, -90 for left, 180 for down.
function vmath_utils.set_go_rotation_from_velocity(velocity, offset_deg) end

---Subtracts gravity * dt from velocity.y (semi-implicit Euler), clamps
---velocity.y between min_y and max_y, then updates position in place using
---the updated velocity.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param gravity number Downward acceleration subtracted from velocity.y.
---@param dt number Delta time in seconds.
---@param min_y number Minimum allowed velocity.y.
---@param max_y number Maximum allowed velocity.y.
function vmath_utils.update_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y) end

---Subtracts gravity * dt from velocity.y (semi-implicit Euler), clamps
---velocity.y between min_y and max_y, updates position in place, and sets
---the calling script's game object position. Must be called from a .script context.
---@param position vector3 Position vector3 to mutate in place.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param gravity number Downward acceleration subtracted from velocity.y.
---@param dt number Delta time in seconds.
---@param min_y number Minimum allowed velocity.y.
---@param max_y number Maximum allowed velocity.y.
function vmath_utils.update_go_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y) end


---Projects velocity onto normal and, if moving into the surface (proj < 0),
---removes that inward component in place: `velocity - proj * normal`.
---@param velocity vector3 Velocity vector3 to mutate in place.
---@param normal vector3 Unit contact normal vector3 (not mutated).
function vmath_utils.slide_velocity(velocity, normal) end