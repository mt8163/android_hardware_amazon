/*
 * SPDX-License-Identifier: Apache-2.0
 */

package vendor.amazon.touch.mediatek;

@VintfStability
interface IGloveMode {
    boolean getEnabled();
    void setEnabled(in boolean enabled);
}

