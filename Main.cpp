#include <iostream>
#include <glad/glad.h> //SIEMPRE va de primeras, ya que GLAD define ciertas cosas que GLFW necesita
//si no va de primeras, chocan y se crea un error
#include <GLFW/glfw3.h>      
//permite que se pueda modificar el tamaño de la ventana sin que se deforme el triángulo
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

const char* vertexShaderSource =
"#version 330 core\n" //le dice a la GPU que usea la versión 3.30
"layout (location=0) in vec3 apos;\n"//se va a recibir un dato de tres numeros que va a llegar por el canal 0
"layout (location=1) in vec3 aColor;\n"//Por el canal 1 se recibe el color del vértice
"out vec3 vertexColor;\n"
"void main()\n"
"{\n"
"gl_Position=vec4(apos.x,apos.y,apos.z,1.0);\n"//posición final del vertice
"vertexColor= aColor;\n"
"}\0";

const char* fragmentShaderSource =
"#version 330 core \n"
"in vec3 vertexColor;\n"//interpolaci+on, por la GPU así mezcla los 3 vertices
"out vec4 FragColor;\n"//envía el color final con rojo, verde, azul y alpha
"void main ()\n"//se establece un mismo color para todo el triángulo
"{\n"
"FragColor=vec4(vertexColor, 1.0f);\n"
"}\n\0";

int main()
{
    //Inicializar GLFW
    glfwInit();//arranca la librería
    //Establecer versión de openGL para GLFW, o sea la 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    //Decirle a GLFW que estamos usando el perfil de CORE, solo funciones modernas
    //Solo se tienen las funciones modernas 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //coordenadas del triángulo, sin importar el tamaño de la ventana 
    //Normalized Device Coordinates
    GLfloat vertices[] = {
        //posiciones             //colores
        -0.5f, -0.5f, 0.0f,       0.773f, 0.200f, 0.392f, // Vértice inferior izquierdo (rosa/rojo: C58864)
         0.5f, -0.5f, 0.0f,       0.992f, 0.510f, 0.388f, // Vértice inferior derecho (naranja: FD8263)
         0.0f,  0.5f, 0.0f,       0.455f, 0.153f, 0.424f  // Vértice superior (morado: 74276C)
    };
    //Se crea la ventana del tamaño 800*800 px y su respectivo nombre
    //NULL para que la ventana no se mueva 
    GLFWwindow* window = glfwCreateWindow(800, 800, "Triángulo", NULL, NULL);
    //Si la ventana falla al crearse, sale el mensaje de error
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);//??
    //GLAD busca en el driver de la tarjeta gráfica todas las funciones de OpenGL
    //Si falla, ninguna función de OpenGL va a funcionar
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    //??
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);//se compila el programa

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    //une los dos shaders anteriores en una sola unidad que la GPU pueda usar para dibujar

    GLuint ShaderProgram = glCreateProgram();
    glAttachShader(ShaderProgram, vertexShader);
    glAttachShader(ShaderProgram, fragmentShader);
    glLinkProgram(ShaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLuint VAO, VBO;
    //VBO: Vertex Buffer Object, memoria dentro de la GPU
    //VAO: Vertex Array Object, guarda la configuración para no repetirla todas las veces
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    //si no está bien configurado, el shader no recibirá nada
    //Atributo 0: salta de 6 en 6 floats, empieza en el byte 0 para la posicion
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //Atributo 1: salta de 6 en 6 floats, despues de la pisicion para el color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //Color de fondo
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);//fondo blanco
    //Limpiar el back buffer
    glClear(GL_COLOR_BUFFER_BIT);
    //cambiar el back por el front buffer
    glfwSwapBuffers(window);

    //RENDER LOOP
    //se repite mientras la ventana esté abierta
    while (!glfwWindowShouldClose(window))
    {
        //pinta todo el fondo
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(ShaderProgram);
        glBindVertexArray(VAO);//activa la configuración de los datos
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    //Limpieza final
    //Al cerrar la ventana, se libera toda la memoria que se reservó
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(ShaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
};