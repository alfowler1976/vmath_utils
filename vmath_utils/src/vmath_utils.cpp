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

static const luaL_reg Module_methods[] =
{
	{"zero_vector3", ZeroVector3},
	{"update_position_with_velocity", update_position_with_velocity},
	{"update_go_position_with_velocity", update_go_position_with_velocity},
	{"update_position_and_velocity_with_gravity", update_position_and_velocity_with_gravity},
	{"update_go_position_and_velocity_with_gravity", update_go_position_and_velocity_with_gravity},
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