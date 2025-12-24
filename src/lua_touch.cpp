#include "lua_touch.h"
#include <map>

// ============================================================================
// CONTEXT STRUCTURE
// ============================================================================

struct TouchContext {
    String module_name;
    int pin;
    bool initialized;

    TouchContext() : module_name(""), pin(-1), initialized(false) {}
};

// Global context storage
static std::map<String, TouchContext*> touch_contexts;

// ============================================================================
// CONTEXT MANAGEMENT
// ============================================================================

static TouchContext* get_touch_context(const char* module_name) {
    if (!module_name || strlen(module_name) == 0) {
        return nullptr;
    }

    String name(module_name);
    auto it = touch_contexts.find(name);
    return (it != touch_contexts.end()) ? it->second : nullptr;
}

// ============================================================================
// PUBLIC API IMPLEMENTATION
// ============================================================================

bool touch_init_c(int pin, const char *module_name) {
    if (!module_name || strlen(module_name) == 0) {
        Serial.println("[TOUCH] Error: Invalid module name");
        return false;
    }

    if (pin < 0) {
        Serial.println("[TOUCH] Error: Invalid pin number");
        return false;
    }

    String name(module_name);

    if (touch_contexts.find(name) != touch_contexts.end()) {
        Serial.printf("[TOUCH] Warning: Module '%s' already initialized\n", module_name);
        return false;
    }

    TouchContext *ctx = new TouchContext();
    ctx->module_name = name;
    ctx->pin = pin;

    pinMode(pin, INPUT);

    ctx->initialized = true;
    touch_contexts[name] = ctx;

    Serial.printf("[TOUCH] Module '%s' initialized (PIN=%d)\n", module_name, pin);

    int test_value = digitalRead(pin);
    Serial.printf("[TOUCH] Initial reading from '%s': %d\n", module_name, test_value);

    return true;
}

int touch_read_c(const char *module_name) {
    TouchContext *ctx = get_touch_context(module_name);

    if (!ctx || !ctx->initialized) {
        return -1;
    }

    return digitalRead(ctx->pin);
}

int touch_detect_c(const char *module_name) {
    TouchContext *ctx = get_touch_context(module_name);

    if (!ctx || !ctx->initialized) {
        return -1;
    }

    return digitalRead(ctx->pin) == HIGH ? 1 : 0;
}

bool touch_stop_c(const char *module_name) {
    TouchContext *ctx = get_touch_context(module_name);

    if (!ctx) {
        return false;
    }

    String name(module_name);
    touch_contexts.erase(name);
    delete ctx;

    Serial.printf("[TOUCH] Module '%s' stopped\n", module_name);
    return true;
}

void touch_cleanup_all_c() {
    for (auto& pair : touch_contexts) {
        delete pair.second;
    }
    touch_contexts.clear();
    Serial.println("[TOUCH] All modules cleaned up");
}

// ============================================================================
// LUA BINDINGS
// ============================================================================

static int lua_touch_read(lua_State *L) {
    const char *module_name = lua_tostring(L, lua_upvalueindex(1));

    int value = touch_read_c(module_name);
    lua_pushinteger(L, value);
    return 1;
}

static int lua_touch_detect(lua_State *L) {
    const char *module_name = lua_tostring(L, lua_upvalueindex(1));

    int result = touch_detect_c(module_name);
    lua_pushboolean(L, result == 1);
    return 1;
}

bool lua_register_touch(lua_State *L, const char *module_name) {
    if (!L || !module_name || strlen(module_name) == 0) {
        Serial.println("[TOUCH] Error: Invalid parameters");
        return false;
    }

    TouchContext *ctx = get_touch_context(module_name);
    if (!ctx || !ctx->initialized) {
        Serial.printf("[TOUCH] Error: Module '%s' not initialized\n", module_name);
        return false;
    }

    lua_newtable(L);

    lua_pushstring(L, module_name);
    lua_pushcclosure(L, lua_touch_read, 1);
    lua_setfield(L, -2, "read");

    lua_pushstring(L, module_name);
    lua_pushcclosure(L, lua_touch_detect, 1);
    lua_setfield(L, -2, "detect");

    lua_setglobal(L, module_name);

    Serial.printf("[TOUCH] Lua module '%s' registered\n", module_name);
    return true;
}
