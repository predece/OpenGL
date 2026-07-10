#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <sstream>

//for loading image
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;

//Programm

glm::vec3 find_center_square();


float angle = 0.0f; //angle
float pieces = 100.f; //fragment for cirlce
float radius = 3.f; //radius circle
float tetta = 0.f; //tetta
float deltaTime = 0.0f; //delta
float lastFrame = 0.0f; //lastFrame
float yaw = 30.f; //up_down
float pitch = -15.0f; //left_right
float cameraSpeed = 20.0f; //camera speed
float rotateSpeed = 140.f; //rotate camera speed
float speedRotateSquare = 1.f; //rotate speed square

int WIDTH = 520; //Window_programm
int HEIGHT = 520; //Window_programm

const float PI = 3.14159265f; //PI const
const float gravity = 6.67 * pow(10, -11); //Gravity const
const int MAX_LIGHT = 2;

//new_cursor_for_player
inline GLFWcursor* create_cursor() {
	unsigned char pixel[16 * 16 * 4];
	memset(pixel, 0xFF, sizeof(pixel));

	GLFWimage image;
	image.width = 16;
	image.height = 16;
	image.pixels = pixel;

	GLFWcursor* cursor = glfwCreateCursor(&image, 0, 0);
	return cursor;
}
///////////////////


//light struct
struct Light {
	float constant;
	float linear;
	float quad;
}; Light light;
inline void push_Light_data() {
	light.constant = 1.0f;
	light.linear = 0.09f;
	light.quad = 0.032f;
};
///////////////////////////Circle
struct Vertex {
	glm::vec3 pos;
	glm::vec3 norm;
	glm::vec3 color;
	glm::vec2 uv;
}; vector<Vertex> vertex;
struct Position_Circle {
	float x;
	float y;
	float z;
};
inline void circle_generated() {
	vertex.push_back({
		glm::vec3(0, 0, 0),
		glm::vec3(0, 1, 0),
		glm::vec3(0, 0, 0),
		glm::vec2(0, 0),
		});
	for (int j = 0; j < pieces; j++){
		tetta = PI * j / pieces;
		for (int i = 0; i < pieces + 1; i++) {
			angle = 2 * PI * i / pieces;
			float x = radius * sin(tetta) * cos(angle);
			float y = radius * sin(tetta) * sin(angle);
			float z = radius * cos(tetta);

			vertex.push_back({
				glm::vec3(x, y, z),
				glm::vec3(0, 1, 0),
				glm::vec3(0.0, 0.0, 0.0),
				glm::vec2(1, 1),
			});
		}
	}
	
}
///////////////////////////////

/////////////////////////////////////Square
float vertices_square[] = {
	// Передняя грань (z = 0.5)
	-0.5f, -0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		0.0f, 0.0f, 1.0f, // 0
	0.5f, -0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		0.0f, 0.0f, 1.0f,  // 1
	-0.5f,  0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		0.0f, 0.0f, 1.0f,  // 2
	0.5f,  0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		0.0f, 0.0f, 1.0f,  // 3
	// Задняя грань (z = -0.5)
	-0.5f, -0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		0.0f, 0.0f, -1.0f,  // 4
	0.5f, -0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		0.0f, 0.0f, -1.0f,  // 5
	-0.5f,  0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		0.0f, 0.0f, -1.0f,  // 6
	0.5f,  0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		0.0f, 0.0f, -1.0f, // 7
	// Левая грань (x = -0.5)
	-0.5f, -0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		-1.0f, 0.0f, 0.0f,  // 8
	-0.5f, -0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		-1.0f, 0.0f, 0.0f,  // 9
	-0.5f,  0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		-1.0f, 0.0f, 0.0f,  // 10
	-0.5f,  0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		-1.0f, 0.0f, 0.0f,  // 11
	// Правая грань (x = 0.5)
	0.5f, -0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		1.0f, 0.0f, 0.0f,  // 12
	0.5f, -0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		1.0f, 0.0f, 0.0f,  // 13
	0.5f,  0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		1.0f, 0.0f, 0.0f,  // 14
	0.5f,  0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		1.0f, 0.0f, 0.0f,  // 15
	// Нижняя грань (y = -0.5)
	-0.5f, -0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		0.0f, -1.0f, 0.0f,  // 16
	0.5f, -0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		0.0f, -1.0f, 0.0f,  // 17
	-0.5f, -0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		0.0f, -1.0f, 0.0f,  // 18
	0.5f, -0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		0.0f, -1.0f, 0.0f,  // 19
	// Верхняя грань (y = 0.5)
	-0.5f,  0.5f, -0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 0.0f,		0.0f, 1.0f, 0.0f,  // 20
	0.5f,  0.5f, -0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 0.0f,		0.0f, 1.0f, 0.0f,  // 21
	-0.5f,  0.5f,  0.5f,	0.3f, 0.4f, 0.5f,		0.0f, 1.0f,		0.0f, 1.0f, 0.0f,  // 22
	0.5f,  0.5f,  0.5f,		0.3f, 0.4f, 0.5f,		1.0f, 1.0f,		0.0f, 1.0f, 0.0f,  // 23
};

////////////////////////////

//vertex index
unsigned int indices_square[] = {
	0, 1, 2,  2, 1, 3,    // Передняя
	4, 5, 6,  6, 5, 7,    // Задняя
	8, 9, 10, 10, 9, 11,  // Левая
	12, 13, 14, 14, 13, 15, // Правая
	16, 17, 18, 18, 17, 19, // Нижняя
	20, 21, 22, 22, 21, 23, // Верхняя
};

/////////////////////Floor
float vertices_floor[] = {
	0.5f, 0.f, -0.5f,		0.0f, 1.0f, 0.0f,		1.0f, 1.0f, //0
	-0.5f, 0.f, -0.5f,		0.0f, 1.0f, 0.0f,		0.f, 1.0f, //1
	-0.5f, 0.f, 0.5f,		0.0f, 1.0f, 0.0f,		0.0f, 0.0f, //2
	0.5f, 0.f, 0.5f,		0.0f, 1.0f, 0.0f,		1.0f, 0.0f, //3
};

//vertex index
unsigned int indices_floor[] = {
	0, 1, 2,
	2, 3, 0,
};
///////////////////////

////////////////mesh
struct Mesh_vertex {
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 uv;
}; vector<Mesh_vertex> mesh;

vector<int> indices_mesh;

inline void generate_Mesh() {
	for (int j = 0; j < pieces; j++) {
		tetta = PI * j / pieces;
		for (int i = 0; i < pieces; i++) {
			angle = 2 * PI * i / pieces;
			float x = radius * sin(tetta) * cos(angle);
			float z = radius * sin(tetta) * sin(angle);
			float y = radius * cos(tetta);

			glm::vec3 normal_mesh = glm::normalize(glm::vec3(x, y, z));

			mesh.push_back({
				glm::vec3(x, y, z),
				normal_mesh,
				glm::vec2((float)i / (pieces - 1), (float)j / pieces),
			});
		}
	}

	for (int j = 0; j < pieces - 1; j++) {        // j - строки (theta)
		for (int i = 0; i < pieces; i++) {        // i - столбцы (phi)
			// Индексы четырех вершин текущей ячейки
			int topLeft = j * pieces + i;                    // (j, i)
			int topRight = j * pieces + (i + 1);  // (j, i+1) с замыканием
			int bottomLeft = (j + 1) * pieces + i;           // (j+1, i)
			int bottomRight = (j + 1) * pieces + (i + 1); // (j+1, i+1)

			// Треугольник 1 (нижний-левый)
			indices_mesh.push_back(topLeft);
			indices_mesh.push_back(bottomLeft);
			indices_mesh.push_back(bottomRight);

			// Треугольник 2 (верхний-правый)
			indices_mesh.push_back(bottomRight);
			indices_mesh.push_back(topRight);
			indices_mesh.push_back(topLeft);
		}
	}

}
/////////////////

glm::vec3 find_center_square() {
	glm::vec3 minn{};
	glm::vec3 maxx{};
	for (int i = 0; i < sizeof(vertices_square) / sizeof(vertices_square[0]); i += 11) {
		minn = min(minn, glm::vec3(vertices_square[i], vertices_square[i + 1], vertices_square[i + 2]));
		maxx = max(maxx, glm::vec3(vertices_square[i], vertices_square[i + 1], vertices_square[i + 2]));
	}
	return (maxx - minn) / 2.0f;
}; const glm::vec3 center = find_center_square();

bool check_touch(glm::vec3 center_object, glm::vec3 pos_camera) {
	float length = sqrt(pow(center_object.x - pos_camera.x, 2) + pow(center_object.y - pos_camera.y, 2) + pow(center_object.z - pos_camera.z, 2));
	glm::vec3 new_pos_camera{};
	if (length <= 2.5f+0.1f) {
		//cout << "Touch";
		new_pos_camera = {};
		return 1;
	}
	return 0;
};

/////////////////////////Sun position
glm::vec3 sun_pos[]{
	glm::vec3(3.f, 4.f, 5.f),
	glm::vec3(-12.f, 4.f, -10.f),
};
///////////////////////

//////////////////////Light position
glm::vec3 LightCombinate(glm::vec3 translate_square, glm::vec3 center_obj) {
	return translate_square + center_obj;
}

struct LightData {
	glm::vec3 LightPos;
	glm::vec3 LightColor;
	float intensity;
};

///////////////////////class Generate_Light
//class LightCombinate {
//	glm::vec3 translate_square;
//	glm::vec3 pos_light;
//
//public:
//	
//};
///////////////////

//GLSL (язык шейдеров)
//////////////////////////vertexShader
const char* vertexShaderSource = R"(
	#version 330 core
	layout (location = 0) in vec3 aPos; //Данные атрибуты получают данные	
	layout (location = 1) in vec3 aColor;	
	layout (location = 2) in vec2 aTexCoord; //UV
	layout (location = 3) in vec3 aNormal;

	//light
	out vec3 FragPos;
	out vec3 Normal;	

	//texture + edge
	out vec3 EdgeColor;
	out vec2 TexCoord;	

	//global const
	uniform mat4 model;
	uniform mat4 view;
	uniform mat4 projection;
	

	void main(){
		vec4 worldPos = model * vec4(aPos, 1.0); //Матричное умножение для получения глобальных координат. 
		FragPos = worldPos.xyz;
		Normal = mat3(transpose(inverse(model))) * aNormal;

		gl_Position = projection * view * worldPos;
		EdgeColor = aColor;
		TexCoord = aTexCoord;
	}
)";
///////////////////////
//Может вернуть лишь один framebuffer
////////////////////////////////FragmentShader
const char* fragmentShaderSource = R"(
	#version 330 core
	in vec3 EdgeColor;

	in vec3 Normal;
	in vec3 FragPos;
	in vec2 TexCoord; //UV

	out vec4 FragColor;

	//uniform_light
	layout(std140) uniform Light { 
		vec3 lightPosition[10];
	}	

	uniform vec3 lightPos; //Source light
	uniform vec3 viewPos; //Position camera
	uniform vec3 lightColor; //Color light	

	//default
	uniform vec3 MyColor; 
	uniform sampler2D ourTexture;	

	//change
	uniform bool stat = true;

	//level floor
	uniform int level_floor = 0;

	void main(){
		const float bridge_color = 0.0f;
		//Ambient Фоновое освещение
		float ambientStrength = 0.2;
		vec3 ambient = ambientStrength * lightColor;

		//Diffuse Рассеянный свет. Свет который равномерно рассеивается
		vec3 norm = normalize(Normal);
		vec3 lightDir = normalize(lightPos - FragPos); //Направляющий вектор относительно фрагмента к источнику света
		float diff = max(dot(norm, lightDir), 0.0);
		vec3 diffuse;
		//check diffuse for floor
		if (FragPos.y < level_floor){ diffuse = vec3(0.0)+bridge_color;}
		else {diffuse = diff * lightColor+bridge_color;};
		
		//Specular Отражение
		float specularStrength = 0.7;
		vec3 viewDir = normalize(viewPos - FragPos); //Направляющий вектор относительно фрагмента к камере
		vec3 reflectDir = reflect(-lightDir, norm); //Отражение вектора от нормали. Отражаем lightDir чтобы он смотрел от источника света к вершине
		float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16); //32 - коэфф. резкости блика
		vec3 specular = specularStrength * spec * lightColor;
	
		vec3 result = (ambient + diffuse) * texture(ourTexture, TexCoord).rgb;
		//if (FragPos.y < 0) {FragColor = vec4(0.0f, 0.0f, 0.0f, 1.0f);};
		if (stat) {FragColor = vec4(result, 1.0f);}
		else {FragColor = vec4(MyColor, 1.0f);};
		//FragColor = vec4(MyColor, 1.0f);
		//FragColor = texture(ourTexture, TexCoord);
	}
)";
/////////////////////////////////


//void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
//{
//	if (key == GLFW_KEY_W && action == GLFW_REPEAT || action == GLFW_PRESS) START_POSITION_Y += velocity[1];
//	if (key == GLFW_KEY_S && action == GLFW_REPEAT || action == GLFW_PRESS) START_POSITION_Y -= velocity[1];
//	if (key == GLFW_KEY_D && action == GLFW_REPEAT || action == GLFW_PRESS) START_POSITION_X += velocity[0];
//	if (key == GLFW_KEY_A && action == GLFW_REPEAT || action == GLFW_PRESS) START_POSITION_X -= velocity[0];
//}

int main() {
	////////////initial finction
	circle_generated();
	push_Light_data();
	generate_Mesh();
	/////////////


	GLFWwindow* window;
	if (!glfwInit()) return -1;

	window = glfwCreateWindow(WIDTH, HEIGHT, "Window", NULL, NULL);
	if (!window) { glfwTerminate(); return -1; };

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

	//Создаём объект программы, который будет содержать связанные шейдеры
	GLuint shaderProgram = glCreateProgram();


	//cursor activate
	GLFWcursor* cursor = create_cursor();
	glfwSetCursor(window, cursor);
	//////////////////////

	//Компиляция вершинного шейдера
	//Создаём объект вершинного шейдера на стороне OpenGL (драйвера/GPU)
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER); //Объявялем шейдер
	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr); //Передаём исходный GLSL-код драйверу OpenGL
	glCompileShader(vertexShader); //Драйвер компилирует GLSL в внутреннее представление, понятное GPU

	//Создаём объект фрагментного шейдера на стороне OpenGL (драйвера/GPU)
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
	glCompileShader(fragmentShader);

	int success;
	char infoLog[1024];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 1024, NULL, infoLog);
		printf("ERROR::SHADER_COMPILATION_ERROR of type: ");
		printf("\n");
		printf(infoLog);
		printf("\n");
	}

	//Прикрепляем шейдер к объекту программы
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);

	glLinkProgram(shaderProgram); //Связываем шейдеры в единую исполняемую программу GPU

	//Помечаем объект шейдера на удаление, так как программа уже содержит его код
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	//VAO хранит состояние вершинных атрибутов:
	// какие VBO подключены и как интерпретировать данные вершин
	GLuint VAO1;
	glGenVertexArrays(1, &VAO1);
	glBindVertexArray(VAO1);

	//Буфер для хранения массива вершин в памяти OpenGL/GPU
	GLuint VBO1;
	glGenBuffers(1, &VBO1); //Создаем буффер
	glBindBuffer(GL_ARRAY_BUFFER, VBO1); //Активируем (первый параметр цель привязки, имя объекта буффера
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_square), vertices_square, GL_STATIC_DRAW); //Копируем массив вершин из RAM в память OpenGL (обычно видеопамять); vertex.data() - указатель на первый элемент массива

	//Буффер на видеокарте для хранения индексов вершин
	GLuint EBO1;
	glGenBuffers(1, &EBO1);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_square), indices_square, GL_STATIC_DRAW);
	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(edge), edge, GL_STATIC_DRAW); //Копируем массив вершин из RAM в память OpenGL (обычно видеопамять)

	//Описываем, как читать данные из VBO:
	// атрибут 0 состоит из трёх float подряд
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0); //VAO запомнил VBO во время вызова :
	glEnableVertexAttribArray(0); //Разрешаем использование атрибута 0

	//Данная функция говорит OpenGl как интерпретировать данные
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1); //Включает атрибут c номером 1 для работы OpenGl

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2); //Включает атрибут c номером 1 для работы OpenGl

	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(8 * sizeof(float)));
	glEnableVertexAttribArray(3); //Включает атрибут c номером 1 для работы OpenGl


	//////////////////VBO2 circle/////////////////////
	GLuint VAO2;
	glGenVertexArrays(1, &VAO2);
	glBindVertexArray(VAO2);

	GLuint VBO2;
	glGenBuffers(1, &VBO2);
	glBindBuffer(GL_ARRAY_BUFFER, VBO2);
	glBufferData(GL_ARRAY_BUFFER, vertex.size() * sizeof(Vertex), vertex.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0); //VAO запомнил VBO во время вызова :
	glEnableVertexAttribArray(0); //Разрешаем использование атрибута 0

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, norm)); //VAO запомнил VBO во время вызова :
	glEnableVertexAttribArray(3); //Разрешаем использование атрибута 0

	//////////////////VBO3 floor/////////////////////
	GLuint VAO3;
	glGenVertexArrays(1, &VAO3);
	glBindVertexArray(VAO3);

	GLuint VBO3;
	glGenBuffers(1, &VBO3);
	glBindBuffer(GL_ARRAY_BUFFER, VBO3);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_floor), vertices_floor, GL_STATIC_DRAW);

	GLuint EBO3;
	glGenBuffers(1, &EBO3);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO3);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_floor), indices_floor, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(3);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	////////////////////////////////////

	/////////////////VBO4 mesh_circle///////////////
	GLuint VAO4;
	glGenVertexArrays(1, &VAO4);
	glBindVertexArray(VAO4);

	GLuint VBO4;
	glGenBuffers(1, &VBO4);
	glBindBuffer(GL_ARRAY_BUFFER, VBO4);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Mesh_vertex) * mesh.size(), mesh.data(), GL_STATIC_DRAW);

	GLuint EBO4;
	glGenBuffers(1, &EBO4);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO4);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_mesh.size() * sizeof(unsigned int), indices_mesh.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Mesh_vertex), (void*)offsetof(Mesh_vertex, pos));
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Mesh_vertex), (void*)offsetof(Mesh_vertex, normal));
	glEnableVertexAttribArray(3);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Mesh_vertex), (void*)offsetof(Mesh_vertex, uv));
	glEnableVertexAttribArray(2);
	////////////////////////////////////

	//////////////////UBO light/////////////////
	GLuint UBO;
	glGenBuffers(1, &UBO);
	glBindBuffer(GL_UNIFORM_BUFFER, UBO);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(LightData)*MAX_LIGHT, nullptr, GL_DYNAMIC_DRAW);
		

	//Отвязываем буффер
	//glBindBuffer(GL_ARRAY_BUFFER, 0);
	//glBindVertexArray(0);
	//glBindBuffer(GL_ARRAY_BUFFER, 1);
	//glBindVertexArray(1);

	///////////////////Uniform//////////////////////
	int colorLocation = glGetUniformLocation(shaderProgram, "MyColor"); //Custom color
	int modelLoc = glGetUniformLocation(shaderProgram, "model"); //Location model
	int viewLoc = glGetUniformLocation(shaderProgram, "view"); //Location view
	int projLoc = glGetUniformLocation(shaderProgram, "projection"); //Перспектива
	int viewLocPos = glGetUniformLocation(shaderProgram, "viewPos"); //Позиция света
	int ourTexture = glGetUniformLocation(shaderProgram, "ourTexture"); //Текстура
	int lightPos = glGetUniformLocation(shaderProgram, "lightPos"); //Location Light
	int lightColor = glGetUniformLocation(shaderProgram, "lightColor"); //Light color
	int statLoc = glGetUniformLocation(shaderProgram, "stat"); //Status
	/////////////////////////////////

	////////////////////mat////////////////////////
	glm::mat4 model_c = glm::mat4(1.0f); //Круг
	glm::mat4 model_floor = glm::mat4(1.0f); //Пол
	glm::mat4 model_Sun = glm::mat4(1.0f); //Свет (куб)
	glm::mat4 model = glm::mat4(1.0f); //Куб
	glm::mat4 view = glm::mat4(1.0f); //Матрица вида
	glm::mat4 projection = glm::mat4(1.0f); //Матрица перспективы
	glm::mat4 model_mesh = glm::mat4(1.0f); //Матрица для mesh 
	/////////////////////////////////////////////

	//Матрица переноса (умножение матрицы на вектор), вторым параметром передаются значения для последнего столбца
	float h = 100.f;
	float angle = 0.0f; // "-" clockwise angle, "+" counterclockwise angle

	////////////model init//////////////////
	model_c = glm::translate(model_c, glm::vec3(0.f, 10.f, 10.f)); //translate for circle
	model_floor = glm::scale(model_floor, glm::vec3(50.0f, 50.0f, 50.0f)); //size floor
	model = glm::translate(model, glm::vec3(0.0f, 2.5f, 0.f));
	model = glm::scale(model, glm::vec3(5.0f, 5.0f, 5.0f)); //size square
	model = glm::rotate(model, glm::radians(angle), glm::vec3(0.f, 0.f, 1.f)); //матрица Родрига
	model_Sun = glm::translate(model_Sun, glm::vec3(5.0f, 5.0f, 5.0f)); //translate for SUN
	model_mesh = glm::translate(model_mesh, glm::vec3(0.f, 8.0f, 0.f));
	/////////////////////////////////

	///////view+projection/////////////
	view = glm::translate(view, glm::vec3(0.0f, 1.0f, -3.0f));
	projection = glm::perspective(glm::radians(130.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.f); //Вертикальный угол обзора; отношение сторон; Ближняя плоскость отсечения; Дальняя пласкость отсечения;
	/////////////////////////////////

	////////////////vec////////////////
	glm::vec3 cameraPos(-18.0f, 13.0f, -10.0f); //Position player in map
	glm::vec3 cameraPosPrelim(-18.0f, 13.0f, -10.f); //Preliminary position player in map
	glm::vec3 worldUp(0.0f, 1.0f, 0.0f); //Направление WorldUp
	glm::vec3 left(1.0f, 0.0f, 0.0f); //Направление Left
	glm::vec3 front(0.0f, 0.f, -1.f); //Направление Front
	//glm::vec3 lightPosVec(5.0f, 5.0f, 5.0f); //Position light
	/////////////////////////////////

	/////////////////texture/////////////////////
	int width, height, channels;
	///////////////////texture fot wall 
	unsigned char* data = stbi_load("wall.jpg", &width, &height, &channels, 0);
	if (!data) cout << "Undefind image wall.jpg\n";
	GLuint texture1;
	glGenTextures(1, &texture1);
	glBindTexture(GL_TEXTURE_2D, texture1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); //x
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); //y
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); //Алгоритм фильтрации (GL_TEXTURE_MAG_FILTER) + Linear interpolation
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); //Алгоритм фильтрации (GL_TEXTURE_MAG_FILTER) + 
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);
	width = 0, height = 0, channels = 0;
	//////////////////////

	////////////////////////texture for object
	data = stbi_load("qwe.jpg", &width, &height, &channels, 0);
	if (!data) cout << "Undefind image box.jpg\n";
	GLuint texture2;
	glGenTextures(1, &texture2);
	glBindTexture(GL_TEXTURE_2D, texture2);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); //x
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); //y
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); //Алгоритм фильтрации (GL_TEXTURE_MAG_FILTER) + Linear interpolation
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); //Алгоритм фильтрации (GL_TEXTURE_MAG_FILTER) + 
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);
	width = 0, height = 0, channels = 0;
	//////////////////////

	//glEnable(GL_CULL_FACE);
	//glCullFace(GL_BACK);
	//glFrontFace(GL_CCW);

	glEnable(GL_DEPTH_TEST); //Для отрисовки только ближних граней и вершин
	glViewport(0, 0, WIDTH, HEIGHT);

	

	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glfwGetWindowSize(window, &WIDTH, &HEIGHT);
		glUseProgram(shaderProgram); //Для активации линковки

		glViewport(0, 0, WIDTH, HEIGHT);
		glClearColor(0.33f, 0.2f, 0.115f, 1.0f); //Color background
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Clear window

		//glUniform3fv(lightPos, 1, glm::value_ptr(lightPosVec)); //Light
		//glUniform3f(lightColor, 1.0f, 1.0f, 1.0f); //Color Light

		//color rgb
		//float x = sin(time * 0.2f) + 1.0f / 2.f;
		//float y = sin(time) + 1.0f / 2.f;
		//float z = cos(time) + 1.0f / 2.f;
		//////

		float time = glfwGetTime();
		
		deltaTime = time - lastFrame;
		lastFrame = time;

		front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
		front.y = sin(glm::radians(pitch));
		front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
		front = glm::normalize(front);

		///////////rotate camera
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
			cameraPosPrelim += cameraSpeed * deltaTime * front;
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
			cameraPosPrelim -= cameraSpeed * deltaTime * front;
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
			cameraPosPrelim -= cameraSpeed * deltaTime * glm::normalize(glm::cross(front, worldUp));
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
			cameraPosPrelim += cameraSpeed * deltaTime * glm::normalize(glm::cross(front, worldUp));
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
			//cameraPos += cameraSpeed * deltaTime * glm::normalize(glm::cross(front, (front.x == glm::radians(0.f) || front.x == glm::radians(180.f)) ? glm::vec3(0.f, 0.0f, 1.f) : left));
			cameraPosPrelim += cameraSpeed * deltaTime * worldUp;
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
			//cameraPos -= cameraSpeed * deltaTime * glm::normalize(glm::cross(front, (front.x == glm::radians(0.f) || front.x == glm::radians(180.f)) ? glm::vec3(0.f, 0.0f, 1.f) : left));
			cameraPosPrelim -= cameraSpeed * deltaTime * worldUp;
		if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
			yaw -= rotateSpeed * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
			yaw += rotateSpeed * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
			pitch += rotateSpeed * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
			pitch -= rotateSpeed * deltaTime;
		////////////////
		model = glm::rotate(model, speedRotateSquare*deltaTime, glm::vec3(1.f, 0.f, 0.f));
		//speedRotateSquare += 0.0000001f*deltaTime;
		//////////////////
		glm::vec3 center_square = find_center_square();
		bool stat = check_touch(center_square, cameraPosPrelim);

		if (stat) cameraPosPrelim = cameraPos;

		///////////////
		if (cameraPosPrelim.y < 1.f) cameraPosPrelim.y = 1.0f; //translate player for XYZ|y = 2.0f

		//check_position(cameraPos, )

		if (pitch >= 89.99) pitch = 89.99f;
		if (pitch <= -89.99) pitch = -89.99f;

		///////////////
		cameraPos = cameraPosPrelim;
		//////////////

		////////////////Name window/////////////////
		stringstream ss;
		string title = ss.str();
		ss << "X: " << (int)cameraPos[0] << " Y: " << (int)cameraPos[1] << " Z: " << (int)cameraPos[2] << " yaw: " << yaw << " pitch: " << pitch << endl;
		title = ss.str();
		glfwSetWindowTitle(window, title.c_str());
		////////////////////////////////////////

		///////////////for camera///////////////////
		view = glm::lookAt(cameraPos, cameraPos + front, worldUp); //матрица для проборазования в мировые
		projection = glm::perspective(glm::radians(60.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 800.f); //Вертикальный угол обзора; отношение сторон; Ближняя плоскость отсечения; Дальняя пласкость отсечения;
		//////////////////////////////////////////

		//model = glm::rotate(glm::mat4(1.0f), time * 0.5f, glm::vec3(0.5f, 1.0f, 0.0f));

		//////////////////////floor
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture1);
		glUniform1i(ourTexture, 1);
		glUniform1i(statLoc, GL_TRUE);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_floor));
		glBindVertexArray(VAO3);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		/////////////////////square
		glActiveTexture(GL_TEXTURE1); //Активация текстурного юнита
		glBindTexture(GL_TEXTURE_2D, texture2); //Привязка текстуры к текстурному юниту
		glUniform1i(ourTexture, 0); //использование текстурного юнита 0
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniform3fv(viewLocPos, 1, glm::value_ptr(cameraPos));
		//glUniform3f(colorLocation, x, y, z);
		glUniform1i(statLoc, GL_TRUE);
		glBindVertexArray(VAO1);
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0); //Автоматически использует прилинокванные шейдеры из FragmentShader
		//glUniform3f(colorLocation, 0.1f, 0.1f, 0.5f);

		///////////////////////circle
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniform1i(statLoc, GL_TRUE);
		glBindVertexArray(VAO2);
		glDrawArrays(GL_TRIANGLE_FAN, 0, vertex.size());


		////////////////////////Sun
		glUniform1i(statLoc, GL_FALSE);
		glUniform3f(colorLocation, 1.0f, 1.0f, 1.0f);
		glUniform3f(lightColor, 1.0f, 1.0f, 1.0f); //Color Light

		vector<LightData> lightData;
		for (const auto& mod : sun_pos){
			//glUniform3fv(lightPos, 1, glm::value_ptr(LightCombinate(mod, center))); //Light
			//cout << LightCombinate(mod, center).x << LightCombinate(mod, center).y << LightCombinate(mod, center).z << endl;
			LightData light;
			light.LightPos = LightCombinate(mod, center);
			light.LightColor = glm::vec3(1.f, 1.f, 1.f);
			light.intensity = 1.0f;
			lightData.push_back(light);

			glBindVertexArray(VAO1);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(glm::translate(model_Sun, mod)));
			glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		}
		glBindBuffer(GL_UNIFORM_BUFFER, UBO);
		glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightData) * lightData.size(), lightData.data());
		glBindBuffer(GL_UNIFORM_BUFFER, 0);

		glUniform1i(statLoc, GL_TRUE);


		/////////////////////Mesh 
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_mesh));
		glBindVertexArray(VAO4);
		glDrawElements(GL_TRIANGLES, indices_mesh.size(), GL_UNSIGNED_INT, 0);


		////////////other

		//Спиральная восьмерка с закгрулением
		//for (int i = 0; i < pieces; i++) {
		//	angle = 2 * PI * i / pieces;
		//	tetta = 2 * PI * i / pieces;
		//	float x = 1.f + radius*sin(tetta)*cos(angle) / 5.0;
		//	float z = 1.f + radius*sin(tetta)*sin(angle) / 5.0;
		//	float y = radius * cos(tetta) / 5.0;
		//	model_c = glm::translate(model, glm::vec3(x, y, z));
		//	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
		//	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		//}

		//kall Saturn_1_0
		//glBindVertexArray(VAO1);
		//for (int i = 0; i < 360; i++) {
		//	tetta = PI * i / pieces;
		//	//tetta = (PI * i / 360);
		//	for (int j = 0; j < pieces; j++) {
		//		angle = 2 * PI * j / pieces;
		//		float x = radius * sin(tetta) * cos(angle);
		//		float z = radius * sin(tetta) * sin(angle);
		//		float y = radius * (tetta);
		//		model_c = glm::translate(model, glm::vec3(x, y, z));
		//		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
		//		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		//	}
		//}

		//bone
		//for (int i = 0; i < 360; i++) {
		//	tetta = PI * i / 360 ;
		//	
		//	//tetta = (PI * i / 360);
		//	for (int j = 0; j < pieces; j++) {
		//		angle = 2 * PI * j / pieces;
		//		float x = radius * sin(tetta) * cos(angle);
		//		float z = radius * sin(tetta) * sin(angle);
		//		float y = radius * cos(tetta) / 5.0;
		//		model_c = glm::translate(model, glm::vec3(x, y, y));
		//		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
		//		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		//	}
		//}


		//Project X
		//glUniform1i(statLoc, GL_TRUE);
		//glBindVertexArray(VAO1);
		//for (int i = 0; i < 360; i++) {
		//	tetta = (PI * i / 360);
		//	for (int j = 0; j < pieces; j++) {
		//		angle = 2 * PI * j / pieces;
		//		float x = radius * sin(tetta) * cos(angle);
		//		float z = radius * sin(tetta) * sin(angle);
		//		float y = radius * cos(i);
		//		model_c = glm::translate(model, glm::vec3(x, y, z));
		//		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
		//		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		//	}
		//}

		/*glUniform1i(statLoc, GL_TRUE);
		glBindVertexArray(VAO1);
		for (int i = 0; i < 360; i++) {
			tetta = (PI * i / 360);
			for (int j = 0; j < pieces; j++) {
				angle = 2 * PI * j / pieces;
				float x = radius * sin(tetta) * cos(angle);
				float z = radius * sin(tetta) * sin(angle);
				float y = radius * cos(tetta);
				model_c = glm::translate(model, glm::vec3(x, y, z));
				glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model_c));
				glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
			}
		}*/



		//glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

		//glDrawElements(GL_LINES, 24, GL_UNSIGNED_INT, (void*)(36 * sizeof(GLuint))); //Читает EBO
		//glPolygonMode(GL_FRONT, GL_TRIANGLES);
		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); //Только ребра трегуольников
		glfwSwapInterval(1);
		glfwSwapBuffers(window); //Передний и задний буферы меняются местами, и изображение появляется на экране.

	}

	glfwTerminate();
	return 0;
}
