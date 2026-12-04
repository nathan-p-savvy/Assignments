### Nathaniel Pacete

## Example Commands

1. **Apply sharpen and emboss convolution kernels:**
   ```bash
   ./build/imgtool images/Hulda.png out_sharpen_emboss.png --sharpen --emboss
   ```

2. **Edge detection followed by inversion:**
   ```bash
   ./build/imgtool images/Hulda.png out_edges.png --edgeDetect --invert
   ```

3. **Apply the custom `vivid` preset (`gaussian -> sharpen -> brighten(20)`):**
   ```bash
   ./build/imgtool images/Hulda.png out_vivid.png --preset vivid
   ```
   The `vivid` preset smooths high-frequency noise with a Gaussian blur, restores crisp edges with a sharpen kernel, and lifts overall brightness by 20.

4. **Combine brightness adjustment, `sketch` preset, and 90° rotation:**
   ```bash
   ./build/imgtool images/Hulda.png out_sketch.png -b 20 --preset sketch -r 90
   ```

5. **Gaussian blur followed by horizontal flip:**
   ```bash
   ./build/imgtool images/Hulda.png out_soft_flip.png --gaussian --flipH
   ```

### Test Output
PASS Matrix rows
PASS Matrix cols
PASS Matrix at(1, 2)
PASS Matrix at(2, 0) throws
PASS Matrix wrong value count throws
PASS Matrix forEach doubles
PASS Color clamps in constructor
PASS Color + int clamps
PASS Color * 0.5
PASS Color fromHex
PASS Color fromHex bad input throws
PASS Color operator[] green
PASS sharpen sums to 1 (within 0.000000)
PASS edgeDetect sums to 0 (within 0.000000)
PASS 2x2 kernel throws
PASS nested pipeline name
PASS nested pipeline applies in order
PASS empty Matrix is empty
PASS empty Matrix at(0, 0) throws
PASS non-empty Matrix is not empty
PASS Matrix negative row throws
PASS Matrix negative col throws
PASS Matrix operator<< format
PASS Matrix<Color> element access
PASS Color::gray
PASS Color::gray clamps high
PASS Color::fromHex without #
PASS Color::fromHex non-hex throws
PASS Color operator[] out of range throws
PASS Color luminance rounds exact gray
PASS Color + Color clamps high
PASS Color - Color clamps low
PASS Color + negative int clamps low
PASS double * Color friend operator
PASS Color != operator
PASS Color operator<< format
PASS boxBlur sums to 1 (within 0.000000)
PASS gaussianBlur sums to 1 (within 0.000000)
PASS emboss sums to 1 (within 0.000000)
PASS Rotate 90 swaps rows and cols
PASS Rotate 90 top-left pixel
PASS Rotate 90 bottom-right pixel
PASS vivid preset composite name
ALL PASS: 43 passed, 0 failed