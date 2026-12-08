/* SPDX-License-Identifier: GPL-2.0 */

/*
 * (C) COPYRIGHT 2021 Samsung Electronics Inc. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, you can access it online at
 * http://www.gnu.org/licenses/gpl-2.0.html.
 */

/*
 * 6.1 port: the global PM_QOS classes (PM_QOS_BUS_THROUGHPUT,
 * PM_QOS_CLUSTER*_FREQ_MIN) and pm_qos_add/update/remove_request() were
 * removed. The proper replacement is dev_pm_qos or the interconnect
 * framework, wired to the Exynos devfreq drivers. For bringup the requests
 * are no-ops.
 */

#include <gpexbe_qos.h>
#include "gpexbe_qos_internal.h"

void gpexbe_qos_request_add(mali_pmqos_flags type)
{
	/* TODO(6.1): dev_pm_qos / interconnect */
}

void gpexbe_qos_request_remove(mali_pmqos_flags type)
{
	/* TODO(6.1): dev_pm_qos / interconnect */
}

void gpexbe_qos_request_update(mali_pmqos_flags type, s32 clock)
{
	/* TODO(6.1): dev_pm_qos / interconnect */
}

void gpexbe_qos_request_unset(mali_pmqos_flags type)
{
	/* TODO(6.1): dev_pm_qos / interconnect */
}
