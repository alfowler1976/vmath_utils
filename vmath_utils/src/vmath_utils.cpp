#define LIB_NAME "vmath_utils"
#define MODULE_NAME "vmath_utils"

#include <assert.h>
#include <dmsdk/sdk.h>
#include <dmsdk/gameobject/gameobject.h>
#include <dmsdk/gameobject/script.h>

static inline dmVMath::Point3 ApplyVelocity(dmVMath::Vector3* pos, const dmVMath::Vector3* vel, float dt)
{
	float px = pos->getX() + vel->getX() * dt;
	float py = pos->getY() + vel->getY() * dt;
	float pz = pos->getZ() + vel->getZ() * dt;

	pos->setX(px);
	pos->setY(py);
	pos->setZ(pz);

	return dmVMath::Point3(px, py, pz);
}

static inline dmVMath::Point3 ApplyGravityAndVelocity(dmVMath::Vector3* pos, dmVMath::Vector3* vel, float gravity, float dt)
{
	float vx = vel->getX();
	float vy = vel->getY() - gravity * dt;
	float vz = vel->getZ();

	float px = pos->getX() + vx * dt;
	float py = pos->getY() + vy * dt;
	float pz = pos->getZ() + vz * dt;

	vel->setY(vy);

	pos->setX(px);
	pos->setY(py);
	pos->setZ(pz);

	return dmVMath::Point3(px, py, pz);
}

// vmath_utils.zero_vector3(v)
static int ZeroVector3(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* v = dmScript::CheckVector3(L, 1);
	v->setX(0.0f);
	v->setY(0.0f);
	v->setZ(0.0f);
	return 0;
}

// vmath_utils.update_position_with_velocity(position, velocity, dt)
static int update_position_with_velocity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	const dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float dt = static_cast<float>(luaL_checknumber(L, 3));

	ApplyVelocity(pos, vel, dt);
	return 0;
}

// vmath_utils.update_go_position_with_velocity(position, velocity, dt)
// Updates position in place and applies it to the calling script's game object.
static int update_go_position_with_velocity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	const dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float dt = static_cast<float>(luaL_checknumber(L, 3));

	dmVMath::Point3 new_pos = ApplyVelocity(pos, vel, dt);
	dmGameObject::SetPosition(instance, new_pos);
	return 0;
}

// vmath_utils.update_position_and_velocity_with_gravity(position, velocity, gravity, dt)
// Subtracts gravity * dt from velocity.y (semi-implicit Euler), then updates position.
static int update_position_and_velocity_with_gravity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float gravity = static_cast<float>(luaL_checknumber(L, 3));
	float dt = static_cast<float>(luaL_checknumber(L, 4));

	ApplyGravityAndVelocity(pos, vel, gravity, dt);
	return 0;
}

// vmath_utils.update_go_position_and_velocity_with_gravity(position, velocity, gravity, dt)
// Subtracts gravity * dt from velocity.y, updates position in place, and applies it to the calling script's game object.
static int update_go_position_and_velocity_with_gravity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float gravity = static_cast<float>(luaL_checknumber(L, 3));
	float dt = static_cast<float>(luaL_checknumber(L, 4));

	dmVMath::Point3 new_pos = ApplyGravityAndVelocity(pos, vel, gravity, dt);
	dmGameObject::SetPosition(instance, new_pos);
	return 0;
}


static inline bool ComputeCollisionOffset(dmVMath::Vector3* correction, const dmVMath::Vector3* normal, float distance,float* out_cx,float* out_cy,float* out_cz)
{
	float nx = normal->getX();
	float ny = normal->getY();
	float nz = normal->getZ();

	float proj = correction->getX() * nx + correction->getY() * ny + correction->getZ() * nz;
	float remaining = distance - proj;

	if (remaining > 0.0f)
	{
		float cx = nx * remaining;
		float cy = ny * remaining;
		float cz = nz * remaining;

		correction->setX(correction->getX() + cx);
		correction->setY(correction->getY() + cy);
		correction->setZ(correction->getZ() + cz);

		*out_cx = cx;
		*out_cy = cy;
		*out_cz = cz;
		return true;
	}

	return false;
}

static inline bool ApplyCollisionCorrection(dmVMath::Vector3* pos, dmVMath::Vector3* correction, const dmVMath::Vector3* normal, float distance,dmVMath::Point3* out_new_pos)
{
	float px = pos->getX();
	float py = pos->getY();
	float pz = pos->getZ();

	float cx, cy, cz;
	if (!ComputeCollisionOffset(correction, normal, distance, &cx, &cy, &cz))
	{
		return false;
	}

	px += cx;
	py += cy;
	pz += cz;

	pos->setX(px);
	pos->setY(py);
	pos->setZ(pz);

	if (out_new_pos)
	{
		*out_new_pos = dmVMath::Point3(px, py, pz);
	}
	
	return true;
}

// vmath_utils.apply_collision_correction(position, correction, normal, distance)
// Projects correction onto normal and, if distance - proj > 0, pushes both correction and position out in place.
static int apply_collision_correction(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* correction = dmScript::CheckVector3(L, 2);
	const dmVMath::Vector3* normal = dmScript::CheckVector3(L, 3);
	float distance = static_cast<float>(luaL_checknumber(L, 4));

	ApplyCollisionCorrection(pos, correction, normal, distance, nullptr);
	return 0;
}

// vmath_utils.apply_go_collision_correction(position, correction, normal, distance)
// Same as apply_collision_correction, and sets the calling script's game object position if pushed out.
static int apply_go_collision_correction(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* correction = dmScript::CheckVector3(L, 2);
	const dmVMath::Vector3* normal = dmScript::CheckVector3(L, 3);
	float distance = static_cast<float>(luaL_checknumber(L, 4));

	dmVMath::Point3 new_pos;
	if (ApplyCollisionCorrection(pos, correction, normal, distance, &new_pos))
	{
		dmGameObject::SetPosition(instance, new_pos);
	}
	return 0;
}

// vmath_utils.apply_go_collision_correction_auto(correction, normal, distance)
// Reads the calling script's game object position, applies collision correction in place, and writes it back if pushed out.
static int apply_go_collision_correction_auto(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	dmVMath::Vector3* correction = dmScript::CheckVector3(L, 1);
	const dmVMath::Vector3* normal = dmScript::CheckVector3(L, 2);
	float distance = static_cast<float>(luaL_checknumber(L, 3));

	float cx, cy, cz;
	if (ComputeCollisionOffset(correction, normal, distance, &cx, &cy, &cz))
	{
		dmVMath::Point3 pos = dmGameObject::GetPosition(instance);
		pos.setX(pos.getX() + cx);
		pos.setY(pos.getY() + cy);
		pos.setZ(pos.getZ() + cz);
		dmGameObject::SetPosition(instance, pos);
	}
	return 0;
}


// vmath_utils.bounce_velocity(velocity, normal, bounce_factor)
// Mutates velocity in place when moving into the surface (dot < 0):
//   velocity -= normal * (2 * dot * bounce_factor)
// Note: bounce_factor = 0.5 slides, 1.0 gives full reflection.
static int bounce_velocity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 1);
	const dmVMath::Vector3* normal = dmScript::CheckVector3(L, 2);
	float bounce_factor = static_cast<float>(luaL_checknumber(L, 3));

	float nx = normal->getX();
	float ny = normal->getY();
	float nz = normal->getZ();

	float vx = vel->getX();
	float vy = vel->getY();
	float vz = vel->getZ();

	float dot = vx * nx + vy * ny + vz * nz;
	if (dot < 0.0f)
	{
		float scale = 2.0f * dot * bounce_factor;
		vel->setX(vx - nx * scale);
		vel->setY(vy - ny * scale);
		vel->setZ(vz - nz * scale);
	}

	return 0;
}

static const float DEG_TO_HALF_RAD = 0.00872664625997164788f; // (pi / 180) * 0.5

static inline void VelocityToQuat(const dmVMath::Vector3* velocity,float offset_deg, dmVMath::Quat* out_q)
{
	float dx = velocity->getX();
	float dy = velocity->getY();
	float dz = velocity->getZ();

	float len_sq = dx * dx + dy * dy + dz * dz;
	if (len_sq <= 1e-12f)
	{
		// Zero-length velocity; avoid NaN and return identity
		*out_q = dmVMath::Quat::identity();
		return;
	}

	float inv_len = 1.0f / sqrtf(len_sq);
	float vx = dx * inv_len;
	float vy = dy * inv_len;
	float vz = dz * inv_len;

	dmVMath::Quat q;
	// Dot product with default base direction (0, 1, 0) is simply vy
	if (vy > 0.999999f)
	{
		q = dmVMath::Quat::identity();
	}
	else if (vy < -0.999999f)
	{
		// Exact 180 deg rotation around Z axis
		q = dmVMath::Quat(0.0f, 0.0f, 1.0f, 0.0f);
	}
	else
	{
		// Shortest-arc quaternion from v1=(0,1,0) to v2=(vx,vy,vz):
		// cross(v1, v2) = (vz, 0, -vx), w = 1 + dot(v1, v2) = 1 + vy
		float cx = vz;
		float cz = -vx;
		float w = 1.0f + vy;
		float q_inv_len = 1.0f / sqrtf(cx * cx + cz * cz + w * w);
		q = dmVMath::Quat(cx * q_inv_len, 0.0f, cz * q_inv_len, w * q_inv_len);
	}

	if (offset_deg != 0.0f)
	{
		float half_rad = offset_deg * DEG_TO_HALF_RAD;
		dmVMath::Quat q_offset(0.0f, 0.0f, sinf(half_rad), cosf(half_rad));
		q = q * q_offset;
	}

	*out_q = q;
}

// vmath_utils.velocitytoquat(velocity [, offset_deg])
// Computes the shortest-arc quaternion from (0, 1, 0) to velocity, with an optional local Z degree offset.
static int velocitytoquat(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 1);

	const dmVMath::Vector3* velocity = dmScript::CheckVector3(L, 1);
	float offset_deg = static_cast<float>(luaL_optnumber(L, 2, 0.0));
	dmVMath::Quat q;
	VelocityToQuat(velocity, offset_deg, &q);
	dmScript::PushQuat(L, q);
	return 1;
}

// vmath_utils.set_go_rotation_from_velocity(velocity [, offset_deg])
// Same as velocitytoquat, applied directly to the calling script's game object rotation.
static int set_go_rotation_from_velocity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	const dmVMath::Vector3* velocity = dmScript::CheckVector3(L, 1);
	float offset_deg = static_cast<float>(luaL_optnumber(L, 2, 0.0));
	dmVMath::Quat q;
	VelocityToQuat(velocity, offset_deg, &q);
	dmGameObject::SetRotation(instance, q);
	return 0;
}

static inline void ApplyGravityAndVelocityClamped(dmVMath::Vector3* pos,dmVMath::Vector3* vel,float gravity,float dt,float min_y,float max_y,dmVMath::Point3* out_new_pos)
{
	float vx = vel->getX();
	float vy = vel->getY() - gravity * dt;
	float vz = vel->getZ();

	if (vy < min_y)
	{
		vy = min_y;
	}
	else if (vy > max_y)
	{
		vy = max_y;
	}

	vel->setY(vy);

	float px = pos->getX() + vx * dt;
	float py = pos->getY() + vy * dt;
	float pz = pos->getZ() + vz * dt;

	pos->setX(px);
	pos->setY(py);
	pos->setZ(pz);

	if (out_new_pos)
	{
		*out_new_pos = dmVMath::Point3(px, py, pz);
	}
}

// vmath_utils.update_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y)
// Subtracts gravity * dt from velocity.y, clamps velocity.y to [min_y, max_y], then updates position in place.
static int update_position_and_velocity_with_gravity_clamped(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float gravity = static_cast<float>(luaL_checknumber(L, 3));
	float dt = static_cast<float>(luaL_checknumber(L, 4));
	float min_y = static_cast<float>(luaL_checknumber(L, 5));
	float max_y = static_cast<float>(luaL_checknumber(L, 6));

	ApplyGravityAndVelocityClamped(pos, vel, gravity, dt, min_y, max_y, nullptr);
	return 0;
}

// vmath_utils.update_go_position_and_velocity_with_gravity_clamped(position, velocity, gravity, dt, min_y, max_y)
// Same as update_position_and_velocity_with_gravity_clamped, and sets the calling script's game object position.
static int update_go_position_and_velocity_with_gravity_clamped(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmGameObject::HInstance instance = dmScript::CheckGOInstance(L);
	dmVMath::Vector3* pos = dmScript::CheckVector3(L, 1);
	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 2);
	float gravity = static_cast<float>(luaL_checknumber(L, 3));
	float dt = static_cast<float>(luaL_checknumber(L, 4));
	float min_y = static_cast<float>(luaL_checknumber(L, 5));
	float max_y = static_cast<float>(luaL_checknumber(L, 6));

	dmVMath::Point3 new_pos;
	ApplyGravityAndVelocityClamped(pos, vel, gravity, dt, min_y, max_y, &new_pos);
	dmGameObject::SetPosition(instance, new_pos);
	return 0;
}


// vmath_utils.slide_velocity(velocity, normal)
// Removes the velocity component pointing into the surface (proj < 0):
//   velocity -= normal * proj
static int slide_velocity(lua_State* L)
{
	DM_LUA_STACK_CHECK(L, 0);

	dmVMath::Vector3* vel = dmScript::CheckVector3(L, 1);
	const dmVMath::Vector3* normal = dmScript::CheckVector3(L, 2);

	float vx = vel->getX();
	float vy = vel->getY();
	float vz = vel->getZ();

	float nx = normal->getX();
	float ny = normal->getY();
	float nz = normal->getZ();

	float proj = vx * nx + vy * ny + vz * nz;
	if (proj < 0.0f)
	{
		vel->setX(vx - nx * proj);
		vel->setY(vy - ny * proj);
		vel->setZ(vz - nz * proj);
	}

	return 0;
}
	

static const luaL_reg Module_methods[] =
{
	{"zero_vector3", ZeroVector3},
	{"update_position_with_velocity", update_position_with_velocity},
	{"update_go_position_with_velocity", update_go_position_with_velocity},
	{"update_position_and_velocity_with_gravity", update_position_and_velocity_with_gravity},
	{"update_go_position_and_velocity_with_gravity", update_go_position_and_velocity_with_gravity},
	{"apply_collision_correction", apply_collision_correction},
	{"apply_go_collision_correction", apply_go_collision_correction},
	{"apply_go_collision_correction_auto", apply_go_collision_correction_auto},
	{"bounce_velocity", bounce_velocity},
	{"velocity_to_quat", velocitytoquat},
	{"set_go_rotation_from_velocity", set_go_rotation_from_velocity},
	{"update_position_and_velocity_with_gravity_clamped", update_position_and_velocity_with_gravity_clamped},
	{"update_go_position_and_velocity_with_gravity_clamped", update_go_position_and_velocity_with_gravity_clamped},
	{"slide_velocity", slide_velocity},
	{0, 0}
};

static void LuaInit(lua_State* L)
{
	int top = lua_gettop(L);
	luaL_register(L, MODULE_NAME, Module_methods);
	lua_pop(L, 1);
	assert(top == lua_gettop(L));
}

static dmExtension::Result AppInitializeVMathUtils(dmExtension::AppParams* params)
{
	return dmExtension::RESULT_OK;
}

static dmExtension::Result InitializeVMathUtils(dmExtension::Params* params)
{
	LuaInit(params->m_L);
	return dmExtension::RESULT_OK;
}

static dmExtension::Result AppFinalizeVMathUtils(dmExtension::AppParams* params)
{
	return dmExtension::RESULT_OK;
}

static dmExtension::Result FinalizeVMathUtils(dmExtension::Params* params)
{
	return dmExtension::RESULT_OK;
}

DM_DECLARE_EXTENSION(vmath_utils, LIB_NAME, AppInitializeVMathUtils, AppFinalizeVMathUtils, InitializeVMathUtils, 0, 0, FinalizeVMathUtils)