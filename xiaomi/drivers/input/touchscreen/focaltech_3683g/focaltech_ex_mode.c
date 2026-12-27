/*
 *
 * FocalTech ftxxxx TouchScreen driver.
 *
 * Copyright (c) 2012-2020, Focaltech Ltd. All rights reserved.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

/*****************************************************************************
*
* File Name: focaltech_ex_mode.c
*
* Author: Focaltech Driver Team
*
* Created: 2016-08-31
*
* Abstract:
*
* Reference:
*
*****************************************************************************/

/*****************************************************************************
* 1.Included header files
*****************************************************************************/
#include "focaltech_core.h"
#include <linux/power_supply.h>

/*****************************************************************************
* 2.Private constant and macro definitions using #define
*****************************************************************************/

/*****************************************************************************
* 3.Private enumerations, structures and unions using typedef
*****************************************************************************/
enum _ex_mode {
	MODE_GLOVE = 0,
	MODE_COVER,
	MODE_CHARGER,
	MODE_EARPHONE,
	MODE_EDGEPALM
};

/*****************************************************************************
* 4.Static variables
*****************************************************************************/

/*****************************************************************************
* 5.Global variable or extern global variabls/functions
*****************************************************************************/

/*****************************************************************************
* 6.Static function prototypes
*******************************************************************************/
static int fts_ex_mode_set_reg(u8 mode_regaddr, u8 mode_regval)
{
	int i = 0;
	u8 val = 0xFF;

	for (i = 0; i < FTS_MAX_RETRIES_WRITEREG; i++) {
		fts_read_reg(mode_regaddr, &val);
		if (val == mode_regval)
			break;
		fts_write_reg(mode_regaddr, mode_regval);
		fts_msleep(1);
	}

	if (i >= FTS_MAX_RETRIES_WRITEREG) {
		FTS_ERROR("set mode(%x) to %x failed,read val:%x", mode_regaddr,
			  mode_regval, val);
		return -EIO;
	} else if (i > 0) {
		FTS_INFO("set mode(%x) to %x successfully", mode_regaddr,
			 mode_regval);
	}
	return 0;
}

static int fts_ex_mode_switch(enum _ex_mode mode, int value)
{
	int ret = 0;

	switch (mode) {
	case MODE_GLOVE:
		ret = fts_ex_mode_set_reg(FTS_REG_GLOVE_MODE_EN,
					  (value ? 0x01 : 0x00));
		if (ret)
			FTS_ERROR("Set MODE_GLOVE to %d failed", value);
		break;
	case MODE_COVER:
		ret = fts_ex_mode_set_reg(FTS_REG_COVER_MODE_EN,
					  (value ? 0x01 : 0x00));
		if (ret)
			FTS_ERROR("Set MODE_COVER to %d failed", value);
		break;
	case MODE_CHARGER:
		ret = fts_ex_mode_set_reg(FTS_REG_CHARGER_MODE_EN,
					  (value ? 0x01 : 0x00));
		if (ret)
			FTS_ERROR("Set MODE_CHARGER to %d failed", value);
		break;
	case MODE_EARPHONE:
		ret = fts_ex_mode_set_reg(FTS_REG_EARPHONE_MODE_EN,
					  (value ? 0x01 : 0x00));
		if (ret)
			FTS_ERROR("Set MODE_EARPHONE to %d failed", value);
		break;
	case MODE_EDGEPALM:
		/* FW defines the following values: 0:vertical, 1:horizontal, USB on the right,
         *                                  2:horizontal, USB on the left
         * If host set the value not defined above, you should have a transition.
         */
		ret = fts_ex_mode_set_reg(FTS_REG_EDGEPALM_MODE_EN, (u8)value);
		if (ret)
			FTS_ERROR("Set MODE_EDGEPALM to %d failed", value);
		break;
	default:
		FTS_ERROR("mode(%d) unsupport", mode);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static ssize_t fts_glove_mode_show(struct device *dev,
				   struct device_attribute *attr, char *buf)
{
	int count = 0;
	u8 reg_addr = FTS_REG_GLOVE_MODE_EN;
	u8 reg_val = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	fts_read_reg(reg_addr, &reg_val);
	count = snprintf(buf + count, PAGE_SIZE, "Glove Mode:%s\n",
			 ts_data->glove_mode ? "On" : "Off");
	count += snprintf(buf + count, PAGE_SIZE, "Glove Reg:0x%02x,val:%d\n",
			  reg_addr, reg_val);
	mutex_unlock(&ts_data->input_dev->mutex);

	return count;
}

static ssize_t fts_glove_mode_store(struct device *dev,
				    struct device_attribute *attr,
				    const char *buf, size_t count)
{
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	if (FTS_SYSFS_ECHO_ON(buf)) {
		FTS_DEBUG("enter glove mode");
		ts_data->glove_mode = ENABLE;
		fts_ex_mode_switch(MODE_GLOVE, ENABLE);
	} else if (FTS_SYSFS_ECHO_OFF(buf)) {
		FTS_DEBUG("exit glove mode");
		ts_data->glove_mode = DISABLE;
		fts_ex_mode_switch(MODE_GLOVE, DISABLE);
	}
	mutex_unlock(&ts_data->input_dev->mutex);
	return count;
}

static ssize_t fts_cover_mode_show(struct device *dev,
				   struct device_attribute *attr, char *buf)
{
	int count = 0;
	u8 reg_addr = FTS_REG_COVER_MODE_EN;
	u8 reg_val = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	fts_read_reg(reg_addr, &reg_val);
	count = snprintf(buf + count, PAGE_SIZE, "Cover Mode:%s\n",
			 ts_data->cover_mode ? "On" : "Off");
	count += snprintf(buf + count, PAGE_SIZE, "Cover Reg:0x%02x,val:%d\n",
			  reg_addr, reg_val);
	mutex_unlock(&ts_data->input_dev->mutex);

	return count;
}

static ssize_t fts_cover_mode_store(struct device *dev,
				    struct device_attribute *attr,
				    const char *buf, size_t count)
{
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	if (FTS_SYSFS_ECHO_ON(buf)) {
		FTS_DEBUG("enter cover mode");
		ts_data->cover_mode = ENABLE;
		fts_ex_mode_switch(MODE_COVER, ENABLE);
	} else if (FTS_SYSFS_ECHO_OFF(buf)) {
		FTS_DEBUG("exit cover mode");
		ts_data->cover_mode = DISABLE;
		fts_ex_mode_switch(MODE_COVER, DISABLE);
	}
	mutex_unlock(&ts_data->input_dev->mutex);
	return count;
}

static ssize_t fts_charger_mode_show(struct device *dev,
				     struct device_attribute *attr, char *buf)
{
	int count = 0;
	u8 reg_addr = FTS_REG_CHARGER_MODE_EN;
	u8 reg_val = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	fts_read_reg(reg_addr, &reg_val);
	count = snprintf(buf + count, PAGE_SIZE, "Charger Mode:%s\n",
			 ts_data->charger_mode ? "On" : "Off");
	count += snprintf(buf + count, PAGE_SIZE, "Charger Reg:0x%02x,val:%d\n",
			  reg_addr, reg_val);
	mutex_unlock(&ts_data->input_dev->mutex);

	return count;
}

static ssize_t fts_charger_mode_store(struct device *dev,
				      struct device_attribute *attr,
				      const char *buf, size_t count)
{
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	if (FTS_SYSFS_ECHO_ON(buf)) {
		FTS_DEBUG("enter charger mode");
		ts_data->charger_mode = ENABLE;
		fts_ex_mode_switch(MODE_CHARGER, ENABLE);
	} else if (FTS_SYSFS_ECHO_OFF(buf)) {
		FTS_DEBUG("exit charger mode");
		ts_data->charger_mode = DISABLE;
		fts_ex_mode_switch(MODE_CHARGER, DISABLE);
	}
	mutex_unlock(&ts_data->input_dev->mutex);
	return count;
}

/* sysfs node: fts_earphone_mode */
static ssize_t fts_earphone_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	int count = 0;
	u8 reg_addr = FTS_REG_EARPHONE_MODE_EN;
	u8 reg_val = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	fts_read_reg(reg_addr, &reg_val);
	count = snprintf(buf + count, PAGE_SIZE, "Earphone Mode:%s\n",
			 ts_data->earphone_mode ? "On" : "Off");
	count += snprintf(buf + count, PAGE_SIZE,
			  "Earphone Reg:0x%02x,val:%d\n", reg_addr, reg_val);
	mutex_unlock(&ts_data->input_dev->mutex);

	return count;
}

static ssize_t fts_earphone_store(struct device *dev,
				  struct device_attribute *attr,
				  const char *buf, size_t count)
{
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	if (FTS_SYSFS_ECHO_ON(buf)) {
		FTS_DEBUG("enter earphone mode");
		ts_data->earphone_mode = ENABLE;
		fts_ex_mode_switch(MODE_EARPHONE, ENABLE);
	} else if (FTS_SYSFS_ECHO_OFF(buf)) {
		FTS_DEBUG("exit earphone mode");
		ts_data->earphone_mode = DISABLE;
		fts_ex_mode_switch(MODE_EARPHONE, DISABLE);
	}
	mutex_unlock(&ts_data->input_dev->mutex);
	return count;
}

/* sysfs node: fts_edgepalm_mode */
static ssize_t fts_edgepalm_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	int count = 0;
	u8 reg_addr = FTS_REG_EDGEPALM_MODE_EN;
	u8 reg_val = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	fts_read_reg(reg_addr, &reg_val);
	count = snprintf(buf + count, PAGE_SIZE, "Edgepalm Mode:%s,value:%d\n",
			 ts_data->edgepalm_mode ? "On" : "Off",
			 ts_data->edgepalm_value);
	count += snprintf(buf + count, PAGE_SIZE,
			  "Edgepalm Reg:0x%02x,val:%d\n", reg_addr, reg_val);
	mutex_unlock(&ts_data->input_dev->mutex);

	return count;
}

static ssize_t fts_edgepalm_store(struct device *dev,
				  struct device_attribute *attr,
				  const char *buf, size_t count)
{
	int value = 0;
	int n = 0;
	struct fts_ts_data *ts_data = dev_get_drvdata(dev);

	mutex_lock(&ts_data->input_dev->mutex);
	n = sscanf(buf, "%d", &value);
	if (n == 1) {
		ts_data->edgepalm_value = value;
		ts_data->edgepalm_mode = !!value;
		fts_ex_mode_switch(MODE_EDGEPALM, value);
	}
	mutex_unlock(&ts_data->input_dev->mutex);
	return count;
}

/* read and write charger mode
 * read example: cat fts_glove_mode        ---read  glove mode
 * write example:echo 1 > fts_glove_mode   ---write glove mode to 01
 */
static DEVICE_ATTR(fts_glove_mode, S_IRUGO | S_IWUSR, fts_glove_mode_show,
		   fts_glove_mode_store);
static DEVICE_ATTR(fts_cover_mode, S_IRUGO | S_IWUSR, fts_cover_mode_show,
		   fts_cover_mode_store);
static DEVICE_ATTR(fts_charger_mode, S_IRUGO | S_IWUSR, fts_charger_mode_show,
		   fts_charger_mode_store);
static DEVICE_ATTR(fts_earphone_mode, S_IRUGO | S_IWUSR, fts_earphone_show,
		   fts_earphone_store);
static DEVICE_ATTR(fts_edgepalm_mode, S_IRUGO | S_IWUSR, fts_edgepalm_show,
		   fts_edgepalm_store);

static struct attribute *fts_touch_mode_attrs[] = {
	&dev_attr_fts_glove_mode.attr,	  &dev_attr_fts_cover_mode.attr,
	&dev_attr_fts_charger_mode.attr,  &dev_attr_fts_earphone_mode.attr,
	&dev_attr_fts_edgepalm_mode.attr, NULL,
};

static struct attribute_group fts_touch_mode_group = {
	.attrs = fts_touch_mode_attrs,
};

static struct fts_ts_data *g_fts_ex_ts;
static struct notifier_block g_fts_psy_nb;
static struct work_struct g_fts_charger_work;
static bool g_fts_psy_registered;

static bool fts_is_charger_online(void)
{
	static const char *const names[] = { "usb", "ac" };
	union power_supply_propval val = { 0 };
	struct power_supply *psy;
	bool online = false;
	int i;

	for (i = 0; i < ARRAY_SIZE(names); i++) {
		psy = power_supply_get_by_name(names[i]);
		if (!psy)
			continue;
		if (power_supply_get_property(psy, POWER_SUPPLY_PROP_ONLINE,
					      &val) == 0 &&
		    val.intval > 0) {
			online = true;
			power_supply_put(psy);
			break;
		}
		power_supply_put(psy);
	}
	return online;
}

static int fts_ex_mode_switch(enum _ex_mode mode, int value);

static void fts_charger_work_fn(struct work_struct *work)
{
	struct fts_ts_data *ts_data = g_fts_ex_ts;
	bool online;

	if (!ts_data || !ts_data->input_dev || ts_data->suspended ||
	    ts_data->fw_loading)
		return;

	online = fts_is_charger_online();
	mutex_lock(&ts_data->input_dev->mutex);
	if (ts_data->charger_mode != online) {
		ts_data->charger_mode = online;
		fts_ex_mode_switch(MODE_CHARGER, online ? ENABLE : DISABLE);
		FTS_INFO("auto charger mode: %s", online ? "On" : "Off");
	}
	mutex_unlock(&ts_data->input_dev->mutex);
}

static int fts_psy_notifier_cb(struct notifier_block *nb, unsigned long event,
			       void *ptr)
{
	struct power_supply *psy = ptr;

	if (event != PSY_EVENT_PROP_CHANGED || !psy || !psy->desc ||
	    !psy->desc->name)
		return NOTIFY_OK;

	if (!strcmp(psy->desc->name, "usb") ||
	    !strcmp(psy->desc->name, "ac") ||
	    !strcmp(psy->desc->name, "battery")) {
		schedule_work(&g_fts_charger_work);
	}
	return NOTIFY_OK;
}

int fts_ex_mode_recovery(struct fts_ts_data *ts_data)
{
	/* Always sync glove/charger registers because FW may reset 0xC0 to 1. */
	fts_ex_mode_switch(MODE_GLOVE, ts_data->glove_mode ? ENABLE : DISABLE);

	if (ts_data->cover_mode) {
		fts_ex_mode_switch(MODE_COVER, ENABLE);
	}

	fts_ex_mode_switch(MODE_CHARGER,
			   ts_data->charger_mode ? ENABLE : DISABLE);
	if (g_fts_psy_registered)
		schedule_work(&g_fts_charger_work);

	if (ts_data->earphone_mode) {
		fts_ex_mode_switch(MODE_EARPHONE, ENABLE);
	}

	if (ts_data->edgepalm_mode) {
		fts_ex_mode_switch(MODE_EDGEPALM, ts_data->edgepalm_value);
	}

	return 0;
}

int fts_ex_mode_init(struct fts_ts_data *ts_data)
{
	int ret = 0;

	g_fts_ex_ts = ts_data;
	ts_data->glove_mode = DISABLE;
	ts_data->cover_mode = DISABLE;
	ts_data->charger_mode = fts_is_charger_online();
	ts_data->earphone_mode = DISABLE;
	ts_data->edgepalm_mode = DISABLE;

	/* Clear FW-default glove mode (0xC0=1) and sync charger noise filter. */
	fts_ex_mode_switch(MODE_GLOVE, DISABLE);
	fts_ex_mode_switch(MODE_CHARGER,
			   ts_data->charger_mode ? ENABLE : DISABLE);

	INIT_WORK(&g_fts_charger_work, fts_charger_work_fn);
	g_fts_psy_nb.notifier_call = fts_psy_notifier_cb;
	if (power_supply_reg_notifier(&g_fts_psy_nb) == 0) {
		g_fts_psy_registered = true;
	} else {
		FTS_ERROR("register power_supply notifier fail");
	}

	ret = sysfs_create_group(&ts_data->dev->kobj, &fts_touch_mode_group);
	if (ret < 0) {
		FTS_ERROR("create sysfs(ex_mode) fail");
		sysfs_remove_group(&ts_data->dev->kobj, &fts_touch_mode_group);
		return ret;
	} else {
		FTS_DEBUG("create sysfs(ex_mode) successfully");
	}

	return 0;
}

int fts_ex_mode_exit(struct fts_ts_data *ts_data)
{
	if (g_fts_psy_registered) {
		power_supply_unreg_notifier(&g_fts_psy_nb);
		g_fts_psy_registered = false;
	}
	cancel_work_sync(&g_fts_charger_work);
	g_fts_ex_ts = NULL;
	sysfs_remove_group(&ts_data->dev->kobj, &fts_touch_mode_group);
	return 0;
}
