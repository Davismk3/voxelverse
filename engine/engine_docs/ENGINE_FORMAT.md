
Formatting scheme for files in engine/.

.hpp files:
- Classes, structs, and enums get a single line comment above them: a Title Case title, then optionally a colon and a regular English sentence.
    // Primitive: A packet of vertices and indices sent to the GPU.
- Attributes are grouped under a single line Title Case comment:
    - Similar attributes share a specific title (e.g. // Size).
    - Many unrelated attributes share the title // Attributes.
- Every attribute gets a short same line comment with important extra information (lowercase, no period).
    float height;  // half the button's height, in window UV units
- no comments should be placed directly under a line of code. if there needs to be one, add an empty line between the line of code and the comment below

.cpp files:
- Functions and class methods get a block comment above them containing:
    1. A title followed by a colon.
    2. The accepted inputs: a value range or short description, depending on the data type.
    3. Optionally, a short description of what the function does.
- '/*' and '*/' go on the first and last lines of the comment, and empty lines inside it are written as '/ -'.
    /* Set Tint:
    / -
    r, g, b ∈ [1, 10].
    / -
    Colors grayscale textures, separate from artificial light. */
