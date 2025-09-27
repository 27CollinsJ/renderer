#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdbool.h>

const char *vertexShaderSource = "// Define OpenGL version (4.6 core)\n"
"#version 460 core\n"
"// Declare all vertex attributes. We use vec3 because there are 3 attributes (x, y, z).\n"
"// You can use up to four, and reference via .x, .y, .z, or .w\n"
"// We also set the location of the input variable\n"
"layout (location=0) in vec3 aPos;\n"
"void main() {\n"
"        // Set output. We need to cast to a vec4 for output\n"
"        gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

// Update window size when resized by user
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

// Function for input processing
void processInput(GLFWwindow *window)
{
	// If esc pressed, set the window closing flag to true
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
		glfwSetWindowShouldClose(window, true);
	}
}

int main()
{
	// Initialise GLFW
  glfwInit();
	// Tell GLFW our OpenGL version
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	// Tell GLFW to use the core OpenGL profile
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	
	// Initialise the window
	GLFWwindow* window = glfwCreateWindow(1200, 600, "Hello World", NULL, NULL);
	if (window == NULL) {
		printf("Failed to create GLFW window");
		// Destroy GLFW if the window creation fails
    glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	// Initialise GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		printf("Failed to initialise GLAD");
    return -1;
	}
	
	// Set window size to 600*1200
  glViewport(0, 0, 600, 1200);
	// Have our resizing function run whenever window size changed
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	
	// Rendering loop - swap buffers and poll events
	while (!glfwWindowShouldClose(window)) {
		// TODO Make a helper function to convert from hex to this weird format
		// Initialise with a blueish colour
		glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// Vertices for a triangle
		// Once vertex coordinates have been processed in the vertex shader, they
		// should be normalised (between -1 and 1 in float form). Anything outside
		// won't be rendered. Here is a map of this:
		//    1
		// -1   1
		//   -1
		float vertices[] = {
			-0.5f, -0.5f, 0.0f,
			0.5f, -0.5f, 0.0f,
			0.0f, 0.5f, 0.0f
		};
		
		// Create vertex buffer object
		unsigned int VBO;
		// Generate VBO buffer by passing buffer ID and the pointer to our object
		glGenBuffers(1, &VBO);
		// Bind to the correct type (GL_ARRAY_BUFFER_BINDING)
		glBindBuffer(GL_ARRAY_BUFFER_BINDING, VBO);
		// Copy vertex data to our vertex buffer object
		// We pass the buffer for data, the size of the data, the actual data, 
		// and how it should be managed.
		// GL_STREAM_DRAW: the data is set once and used at most a few times
		// GL_STATIC_DRAW: the data is set once and used many times
		// GL_DYNAMIC_DRAW: the data is set many times and used many times
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		// Define vertex shader object
		unsigned int vertexShader;
		vertexShader = glCreateShader(GL_VERTEX_SHADER);
		// Attach shader code to vertex shader object
		glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
		glCompileShader(vertexShader);

		// Logging information for shaders
		int success;
		char infoLog[512];
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
			printf("VERTEX SHADER COMPILATION ERROR%s", infoLog);
		}

		// Process inputs - in this case close window on esc
		processInput(window);

		// Swap the displayed and newly rendered buffers
		glfwSwapBuffers(window);
		
		// Poll for events
		glfwPollEvents();
	}

	// Quit GLFW once finished
	glfwTerminate();
  return 0;
}
