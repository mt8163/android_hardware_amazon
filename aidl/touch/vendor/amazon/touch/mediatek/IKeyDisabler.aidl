/*
 * SPDX-License-Identifier: Apache-2.0
 */

package vendor.amazon.touch.mediatek;

@VintfStability
interface IKeyDisabler {
    boolean getEnabled();
    void setEnabled(in boolean enabled);
}

