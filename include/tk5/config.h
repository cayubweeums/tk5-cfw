/* TK5 CFW build-time feature flags and firmware identity constants.
 *
 * Defaults match stock 1.20 parity. Override via compiler -D flags (e.g.
 * -DCONFIG_TK5_FW_MINOR=23 -DCONFIG_TK5_MIDSLEEP_USERLOG=1) for CFW builds.
 */
#ifndef TK5_CONFIG_H
#define TK5_CONFIG_H

#ifndef CONFIG_TK5_FW_MAJOR
#define CONFIG_TK5_FW_MAJOR 1u
#endif

#ifndef CONFIG_TK5_FW_MINOR
#define CONFIG_TK5_FW_MINOR 20u
#endif

#ifndef CONFIG_TK5_MIDSLEEP_USERLOG
#define CONFIG_TK5_MIDSLEEP_USERLOG 0
#endif

#define TK5_APP_FLASH_BASE 0x01E00120u
#define TK5_STOCK_APP_SIZE 291632u

#endif /* TK5_CONFIG_H */
