// Define OpenGL version (4.6 core)
#version 460 core

// Declare all vertex attributes. We use vec3 because there are 3 attributes (x, y, z).
// You can use up to four, and reference via .x, .y, .z, or .w
// We also set the location of the input variable
layout (location=0) in vec3 aPos;

void main() {
	// Set output. We need to cast to a vec4 for output
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}

