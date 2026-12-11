#ifndef SEC_CLASS_H
#define SEC_CLASS_H

#if defined(CONFIG_DRV_SAMSUNG) || defined(CONFIG_SEC_CLASS)
extern struct device *sec_device_create(void *drvdata, const char *fmt);
extern void sec_device_destroy(dev_t devt);
extern struct device *sec_device_find(const char *name);

#else
#define sec_device_create(a, b)		(-1)
#define sec_device_destroy(a)		do { } while (0)
#endif

#endif /* SEC_CLASS_H */
