/*
 * SPDX-License-Identifier: Apache-2.0
 */

package vendor.amazon.touch.mediatek;

import vendor.amazon.touch.mediatek.Gesture;

@VintfStability
interface ITouchscreenGesture {
    Gesture[] getSupportedGestures();
    void setGestureEnabled(in Gesture gesture, in boolean enabled);
}

