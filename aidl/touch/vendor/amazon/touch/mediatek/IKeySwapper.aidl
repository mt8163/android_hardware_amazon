/*
 * SPDX-License-Identifier: Apache-2.0
 */

package vendor.amazon.touch.mediatek;

@VintfStability
interface IKeySwapper {
    boolean getEnabled();
    void setEnabled(in boolean enabled);
}

