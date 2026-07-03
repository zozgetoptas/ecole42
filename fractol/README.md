# 🎨 Fract-ol - Fractal Renderer

A beautiful and interactive fractal visualization engine written in C. Explore the infinite complexity of the Mandelbrot and Julia sets with smooth zooming and real-time rendering.

![Julia Set Visualization](images/julia_sample.png)

---

## ✨ Features

### Core Features
- **Mandelbrot Set**: Classic fractal rendering with full zoom capabilities
- **Julia Set**: Generate Julia fractals with custom complex parameters
- **Smooth Rendering**: Optimized pixel-by-pixel computation with color gradients
- **Interactive Zoom**: Mouse scroll wheel to explore deeper levels of detail
- **Color Mapping**: Beautiful gradient-based coloring based on iteration count
- **High Resolution**: 900×900 pixel window for detailed visualization

### Bonus Features (with `make bonus`)
- 🖱️ **Mouse Movement Navigation**: Drag fractals with mouse to explore different regions
- 🔍 **Smooth Zoom**: Mouse wheel zoom centered on cursor position
- ⚡ **Optimized Performance**: Enhanced rendering with advanced features

---

## 🛠️ Installation & Compilation

### Prerequisites
- **GCC** compiler (with `-Wall -Wextra -Werror` flag support)
- **X11/X-Window System** libraries (Linux)
- **Make** utility

### Build Instructions

#### Standard Version
```bash
cd fract-ol
make
```

Generates executable: `./fractol`

#### Bonus Version (with mouse controls)
```bash
make bonus
```

Generates executable: `./fractol_bonus`

#### Clean up
```bash
make clean      # Remove object files
make fclean     # Remove objects and executables
make re         # Rebuild from scratch
```

---

## 🚀 Usage

### Running the Program

#### Mandelbrot Set
```bash
./fractol mandelbrot
```

#### Julia Set
```bash
./fractol julia <real_part> <imaginary_part>

# Examples:
./fractol julia -0.7 0.27015
./fractol julia -0.4 0.6
./fractol julia 0.285 0.01
./fractol julia -0.8 0.156
```

**Common Julia Parameters:**
| Parameter | Visual | Code |
|-----------|--------|------|
| Classic Spiral | 🌀 | `-0.7 0.27015` |
| Intricate Web | 🕷️ | `-0.4 0.6` |
| Dragon | 🐉 | `0.285 0.01` |
| Explosion | 💥 | `-0.8 0.156` |

---

## 🎮 Controls

### Both Versions
| Action | Control |
|--------|---------|
| **Zoom In** | Mouse Scroll Up / +/= Key |
| **Zoom Out** | Mouse Scroll Down / -/_ Key |
| **Exit** | ESC Key or Close Window |

### Bonus Version Only
| Action | Control |
|--------|---------|
| **Pan/Move** | Click and drag with mouse |
| **Fast Zoom** | Scroll wheel with cursor positioning |

---

## 📐 Technical Details

### Mathematics

The fractals are computed using the iterative formulas:

**Mandelbrot Set:**
```
z(n+1) = z(n)² + c
z(0) = 0
c = pixel coordinate
```

**Julia Set:**
```
z(n+1) = z(n)² + C
z(0) = pixel coordinate
C = constant parameter
```

Each pixel's color is determined by how many iterations before the magnitude exceeds 2 (bounded escape time).

### Color Algorithm
```c
t = iteration_count / MAX_ITERATIONS
R = (9 * t * 255) % 256
G = (15 * t * 255) % 256
B = (30 * t * 255) % 256
```

This creates beautiful smooth gradients across the fractal landscape.

### Performance
- **Maximum Iterations**: 100 (configurable in header)
- **Rendering Speed**: Optimized with `-O3` compilation flag
- **Resolution**: 900×900 pixels = 810,000 computed points per frame
- **Complex Number Arithmetic**: Full double-precision support

---

## 📁 Project Structure

```
fract-ol/
├── main.c                      # Entry point & argument parsing
├── main_bonus.c                # Bonus entry point
├── setup_mlx.c                 # MLX graphics initialization
├── setup_mlx_bonus.c           # Bonus MLX setup (with hooks)
├── drawing_fractal.c           # Core fractal rendering algorithm
├── drawing_fractal_bonus.c     # Bonus rendering features
├── math_utils.c                # Complex number operations
├── math_utils_bonus.c          # Extended math utilities
├── libft_stuff.c               # Custom string/utility functions
├── libft_stuff_bonus.c         # Bonus utilities
├── mouse_zoom_bonus.c          # Mouse wheel zoom handling
├── mouse_move_bonus.c          # Mouse drag navigation
│
├── fractol.h                   # Core header file
├── fractol_bonus.h             # Bonus header file
│
├── minilibx-linux/             # MLX graphics library
├── Makefile                    # Build configuration
└── README.md                   # This file
```

---

## 🎯 How It Works

### Mandelbrot Set Gallery
![Mandelbrot 1](images/mandelbrot_01.png)
![Mandelbrot 2](images/mandelbrot_02.png)

### Julia Set Gallery
![Julia Set 1](images/julia_sample.png)
![Julia Set 2](images/julia_01.png)
![Julia Set 3](images/julia_02.png)

### Rendering Pipeline
1. **Window Setup**: Initialize 900×900 MLX window
2. **Event Loop**: Register keyboard and mouse hooks
3. **Fractal Computation**:
   - For each pixel (x, y):
   - Map pixel to complex plane coordinates
   - Iterate z → z² + c until |z| > 2 or max iterations
   - Map iteration count to color value
   - Draw pixel with computed color
4. **Display**: Put image buffer to window
5. **Interactivity**: Handle zoom/pan events and redraw

### Complex Number Implementation
```c
typedef struct s_complex {
    double re;  // Real part
    double im;  // Imaginary part
} t_complex;
```

---

## 🖼️ Fractal Gallery Examples

### Mandelbrot Set
The classic fractal - explore infinite detail in:
- Main cardioid body
- Circular bulb (period-2 region)
- Intricate spiral arms
- Self-similar structures at all zoom levels

### Julia Sets
Created with different complex parameter values:
- **C = -0.7 + 0.27015i** → Spiral galaxy-like structure
- **C = -0.4 + 0.6i** → Intricate connected web
- **C = 0.285 + 0.01i** → Dragon-like patterns
- **C = -0.8 + 0.156i** → Explosive branching forms

---

## 🔧 Customization

Edit these defines in `fractol.h` or `fractol_bonus.h`:

```c
#define WIDTH 900        // Window width
#define HEIGHT 900       // Window height
#define MAX_ITER 100     // Maximum iterations (higher = more detail)
```

Increase `MAX_ITER` for more detail (but slower rendering):
```c
#define MAX_ITER 256     // For ultra-detailed zoom
```

---

## 📊 Performance Notes

- Rendering time depends on iteration count and zoom depth
- Bonus version with mouse controls maintains smooth 60 FPS
- Uses efficient bit-shifting for color channel management
- Optimized with `-O3` compiler flag for maximum speed

---

## 🐛 Troubleshooting

### Window doesn't open
- Ensure X11 libraries are installed: `sudo apt-get install libx11-dev libxext-dev`
- Check if running in WSL with X server

### Program crashes
- Verify Julia parameters are valid floating-point numbers
- Check command-line arguments match expected format

### Slow rendering
- Reduce `MAX_ITER` value
- Zoom out to see larger region faster
- Use release compilation: `make clean && make`

---

## 📝 Code Style

- Follows **42 School Norm** coding standards
- Proper function documentation headers
- Efficient memory management
- Clean separation of concerns

---

## 🎓 Learning Outcomes

This project demonstrates:
- ✅ Complex number mathematics in C
- ✅ Graphics programming with MLX library
- ✅ Event-driven programming (keyboard/mouse)
- ✅ Efficient pixel manipulation
- ✅ Double-precision floating-point computation
- ✅ Color theory and gradients
- ✅ Build system management with Makefiles

---

## 📜 License

Created as part of 42 School curriculum.

---

## 👨‍💻 Author

**ztoptas** - Created at 42 Kocaeli

---

## 🌟 Tips for Exploration

1. **Start with Mandelbrot** - Use scroll wheel to zoom into intricate patterns
2. **Try Different Julia Parameters** - Each creates unique art
3. **Zoom Deep** - The Mandelbrot set has infinite self-similar structures
4. **Bonus Features** - Use mouse dragging to explore specific regions
5. **Experiment** - Try fractional zoom for artistic effects

---

**Enjoy exploring the infinite beauty of fractals! 🌈**
