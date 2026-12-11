# Game Engine - a Journal
## Vision
The goal of this project is to build a fully functional 3D game engine using only the tools I am allowed.

### Tools
- C++
- Clang
- OpenGL
- Github
- Meson
- Ninja
### References
- LearnOpenGL
- Some other websites

### Rules
- No AI or other code not written by me.

## Entries
### 12/3/26 - worked on starting math library - about 0.75 hours
*This journal - 12/4/26 - about 0.5 hours*

I suddenly gained interest in niche and cool math things, so I decided to start by building a bit of the math library. First, I wanted to build my own sine function, but I had to build two functions first: factorial and power (mimicking cmath)
#### `inline double factorial(int n)`
- I implemented a lookup table for 0-20, giving me O(1) time complexity. I did this using `std::unordered_map`, where the number n going into the function is mapped to its respective factorial. Other than this, numbers less than 0 return 0 as an error, and I do the same for greater than 20 because I have not implemented an efficient function yet. I may implement double factorials later as well, but for now I will focus on factorial. I went with the lookup table and what I have done so far specifically because I know that I need an extremely fast factorial function for trigonometric functions. More on that later.
#### `inline float pow(float base, float exponent)`
- Next step to trigonometric functions: powers. I did this basically modeling the way they are normally calculated. It does not work for non-integer powers, though. I left the base and exponent as floats so I can change this later.
#### `inline float sin(float num)`
- Sine Function! I was able to get error of 0.00000002 going up to 19!. I used the McLaurin series to estimate. I am quite happy with the result. It should be good enough for the game engine, at least for right now.
#### `inline float cos(float num)`
- I implemented this the same way as sine, but using the cosine McLaurin series. I got similar error.
#### `inline float tan(float num)`
- This is sin/cos, so I just returned the quotient of the two previous functions.

### 12/5/26 - got a colored window working and everything installed! - about 1.25 hours
*This journal - 12/6/26 - about 0.04 hours*

I got a window working! I still don't fully understand it but I am working on it. Not much I can say; I got stuff implemented but I didn't necessarily build anything. It was more of a learning day.

### 12/6/26 - got a triangle - about 1.3 hours
*This journal - 12/7/26 - about 0.04 hours*

I got a triangle working! I learned how to use shaders. Mostly a learning day as well. I did not write anything really "new".

### 12/7/26 - 12/9/26 - Shader, Window, and Mesh classes - about 2.75 hours
*This journal - 12/10/26 - about 0.22 hours*

I started abstracting most of the main code into classes. Most is very simple, and not very developed. Here is what I have so far:
#### `class Shader`
- The shader is stored in an id, and initialized in the constructor. First, the shaders from text files are converted into `const char* c`, which is a c-type string. Then, everything is compiled and linked into a shader.
- `void use()` - This method uses the current shader, that is, applies it to the next draw calls.
#### `class Window`
- I basically abstracted all the window code directly into the class. The constructor initializes the OpenGL versions, window, viewport, and sets up the function `static void framebuffer_size_callback(GLFWwindow* window, int width, int height)`. 
- `void swapBuffers()` - Swaps the buffers, using a two-buffer system. This is explained in my comments in the code, but basically the front buffer is displayed while the back is being drawn on, and then they swap to display the next image.
- `void pollEvents()` - Checks for events using `glfwPollEvents()`.
- `GLFWwindow** getWindow()` - Returns a pointer to the window (which is a pointer too hence the double pointer).
#### `class Mesh`
- This class houses the VAOs and VBOs needed for a mesh. Yes, the system is inefficient, but I don't want to overdesign or research such that the purity of the project is ruined. It is okay for now.
- `void draw()` - Binds the VAO, and then draws to the screen. Right now, it is set up to draw a triangle (so the Mesh class is more like a Triangle class). I plan on changing this later but I may leave it now for simplicity.