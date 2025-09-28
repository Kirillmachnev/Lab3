#pragma once

const unsigned int WIDTH = 1280;
const unsigned int HEIGHT = 720;

// положение камеры              x     y     z (перед сценой)
glm::vec3 cameraPos = glm::vec3(5.0f, 1.0f, 5.0f);
// показывает направление "от камеры", вектор, направленный "назад" (0, 0, -1)
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
// задание верхнего вектора камеры (0, 1, 0)
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// угол обзора
float fov = 45.0f;

float angle = -90.0f,
pitch = 0.0f;

float last_X = WIDTH / 2.0f,
last_Y = HEIGHT / 2.0f;
bool first_mouse = true;

float speed = 2.5f,
sensitivity = 0.05f;
bool cursor_unlocked = false;

float delta_time = 0.0f,
last_frame = 0.0f;


void key_input(GLFWwindow* window, float delta_time)
{
	float smooth_movement = speed * delta_time;
	static bool escapePressed = false;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		cameraPos += cameraFront * smooth_movement;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		cameraPos -= cameraFront * smooth_movement;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * smooth_movement;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * smooth_movement;

	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		cameraPos += cameraUp * smooth_movement;
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		cameraPos -= cameraUp * smooth_movement;

	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		if (!escapePressed)
		{
			cursor_unlocked = !cursor_unlocked;
			glfwSetInputMode(window, GLFW_CURSOR, cursor_unlocked ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);

			// Обвновление last_X и last_Y, чтобы избежать резкого смещения обзора
			if (!cursor_unlocked)
			{
				double x_pos, y_pos;
				glfwGetCursorPos(window, &x_pos, &y_pos);
				last_X = x_pos;
				last_Y = y_pos;
				first_mouse = true;
			}
		}
		escapePressed = true;
	}
	else
	{
		escapePressed = false;
	}

}

void mouse_input(GLFWwindow* window, double x_pos, double y_pos)
{
	if (cursor_unlocked) return;

	if (first_mouse)
	{
		last_X = x_pos;
		last_Y = y_pos;
		first_mouse = false;
	}

	float x_offset = x_pos - last_X;
	float y_offset = last_Y - y_pos;
	last_X = x_pos;
	last_Y = y_pos;

	x_offset *= sensitivity;
	y_offset *= sensitivity;

	angle += x_offset;
	pitch += y_offset;

	if (pitch > 89.0f)
		pitch = 89.0f;
	if (pitch < -89.0f)
		pitch = -89.0f;

	glm::vec3 front;
	front.x = cos(glm::radians(angle)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(angle)) * cos(glm::radians(pitch));
	cameraFront = glm::normalize(front);
}
