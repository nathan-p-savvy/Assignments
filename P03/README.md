### Nathaniel Pacete

## Example Commands

1. **Rotate 90° clockwise, convert to grayscale, darken, and invert:**
   ```bash
   ./build/imgtool images/Hulda.png out1.png -r 90 -g -b -30 -i
   ```

2. **Blur the image and flip it vertically:**
   ```bash
   ./build/imgtool images/Hulda.png out2.png --blur --flipV
   ```

3. **Apply a double-inversion identity check (returns the original image):**
   ```bash
   ./build/imgtool images/Hulda.png out3.png -i -i
   ```

4. **Order Comparison A — Rotate 90° clockwise, then flip horizontally:**
   ```bash
   ./build/imgtool images/Hulda.png order_a.png -r 90 -h
   ```

5. **Order Comparison B — Flip horizontally, then rotate 90° clockwise:**
   ```bash
   ./build/imgtool images/Hulda.png order_b.png -h -r 90
   ```

### Why Filter Order Matters
The orders that apply the same filters differ in that the order in which the changes are made drastically change how the image will turn out to be, with Order A's final image facing west and Order B's image facing east.