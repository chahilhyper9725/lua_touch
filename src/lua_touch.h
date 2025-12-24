#ifndef LUA_TOUCH_H
#define LUA_TOUCH_H

#include <Arduino.h>
#include <LuaBLE_OS.h>

/**
 * Initialize a new touch GPIO instance
 *
 * @param pin - Digital pin to read from
 * @param module_name - Unique module name for this instance
 * @return true if successful, false otherwise
 */
bool touch_init_c(int pin, const char *module_name);

/**
 * Register a specific touch instance with Lua using its module name
 * Must be called AFTER touch_init_c() for the corresponding module
 *
 * @param L - Lua state pointer
 * @param module_name - Lua module name (must match the one used in touch_init_c)
 * @return true if registration successful, false otherwise
 */
bool lua_register_touch(lua_State *L, const char *module_name);

/**
 * Read digital value from GPIO (C API)
 *
 * @param module_name - Module name of the touch instance
 * @return 1 if HIGH, 0 if LOW, -1 on error
 */
int touch_read_c(const char *module_name);

/**
 * Detect if touch/signal is present (HIGH state)
 *
 * @param module_name - Module name of the touch instance
 * @return 1 if HIGH, 0 if LOW, -1 on error
 */
int touch_detect_c(const char *module_name);

/**
 * Stop and cleanup a specific touch instance
 *
 * @param module_name - Module name of the touch instance to stop
 * @return true if cleanup successful, false otherwise
 */
bool touch_stop_c(const char *module_name);

/**
 * Stop and cleanup all touch instances
 */
void touch_cleanup_all_c();

#endif
