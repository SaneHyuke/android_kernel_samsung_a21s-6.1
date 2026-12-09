#ifndef _LINUX_INPUT_SEC_CMD_H
#define _LINUX_INPUT_SEC_CMD_H

/*
 * sec_cmd.h - Samsung factory command interface (downstream header).
 * Stub for kernel 6.1 bringup: factory inspection commands are no-ops.
 */

struct sec_cmd_data {
	void *priv;
};

#define SEC_CLASS_DEVT_TSP	0

static inline void sec_cmd_exit(struct sec_cmd_data *sec, int class)
{
}

static inline void sec_cmd_set_default_result(struct sec_cmd_data *sec)
{
}

static inline void sec_cmd_set_cmd_result(struct sec_cmd_data *sec,
					  char *buf, int len)
{
}

static inline void sec_cmd_set_cmd_exit(struct sec_cmd_data *sec)
{
}

static inline void sec_cmd_set_cmd_result_all(struct sec_cmd_data *sec,
					      char *buf, int len,
					      const char *name)
{
}

#endif /* _LINUX_INPUT_SEC_CMD_H */
