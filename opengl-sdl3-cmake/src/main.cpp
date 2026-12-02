#include <random>
#include <iostream>
#include <vector>

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

//transofrm
#include <glm/gtc/matrix_transform.hpp>

int main()
{
    // ==========================================
    // 1. INITIALIZE SDL AND OPENGL
    // ==========================================

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cout << "SDL initialization failed: "
                  << SDL_GetError() << std::endl;
        return -1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

    SDL_Window* window = SDL_CreateWindow(
        "Seven Spaceships",
        800,
        600,
        SDL_WINDOW_OPENGL
    );

    if (!window)
    {
        std::cout << "Window creation failed: "
                  << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!context)
    {
        std::cout << "OpenGL context creation failed!"
                  << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        std::cout << "GLAD initialization failed!"
                  << std::endl;
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // TRANSPARENCY FOR PNG IMAGES
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // ==========================================
    // 2. LOADING SPRITESHEETS & TEXTURES
    // ==========================================
    // ==========================================
    // 2.1. SPACESHIP SPRITESHEET
    // ==========================================
    int width, height, nrChannels;

    unsigned char* spaceshipData = stbi_load(
        "assets/spaceship/Ship1.bmp",
        &width,
        &height,
        &nrChannels,
        0
    );

    if (!spaceshipData)
    {
        std::cout << "Failed to load spaceship image!"
                  << std::endl;

        std::cout << stbi_failure_reason() << std::endl;

        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    std::cout << "Spritesheet loaded!" << std::endl;
    std::cout << "Width: " << width << std::endl;
    std::cout << "Height: " << height << std::endl;

    GLuint texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        width,
        height,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        spaceshipData
    );

    stbi_image_free(spaceshipData);
    // ==========================================
    // 2.2. SPACE BACKGROUND
    // ==========================================
    int bgWidth, bgHeight, bgChannels;
    unsigned char* bgData = stbi_load("src/space_bkg.jpeg", &bgWidth, &bgHeight, &bgChannels, 0);
    if (!bgData)
        {
            bgData = stbi_load("../src/space_bkg.jpeg", &bgWidth, &bgHeight, &bgChannels, 0);
        }
        if (!bgData)
        {
            std::cout << "Failed to load background image: " << stbi_failure_reason() << std::endl;
            SDL_GL_DestroyContext(context);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return -1;
        }

        GLuint bgTexture;
        glGenTextures(1, &bgTexture);
        glBindTexture(GL_TEXTURE_2D, bgTexture);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // space_bkg.jpeg je širine 547px (547 * 3 = 1641 bajt, nije djeljivo s 4!)
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        GLenum bgFormat = (bgChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            bgFormat,
            bgWidth,
            bgHeight,
            0,
            bgFormat,
            GL_UNSIGNED_BYTE,
            bgData
        );
        glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(bgData);
    // ==========================================
    // 2.3. ROCKS FOR PARALLAX EFFECT
    // ==========================================
    auto loadRockTexture = [&](const char* path) -> GLuint {
        int w, h, ch;
        unsigned char* img = stbi_load(path, &w, &h, &ch, 4);
        if (!img) {
            std::cout << "Failed to load rock texture (" << path << "): "
                      << stbi_failure_reason() << std::endl;
            return 0;
        }
        GLuint tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, img);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(img);
        return tex;
    };

    GLuint rocksLeftTex  = loadRockTexture("assets/rocks_left.png");
    GLuint rocksRightTex = loadRockTexture("assets/rocks_right.png");

    // ==========================================
    // 2.4. LONER SPRITESHEET
    // ==========================================
    int lonerImgW, lonerImgH, lonerChannels;
    unsigned char* lonerData = stbi_load("assets/LonerA.bmp", &lonerImgW, &lonerImgH, &lonerChannels, 0);
    if (!lonerData)
    {
        std::cout << "Failed to load LonerA.bmp: " << stbi_failure_reason() << std::endl;
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    GLuint lonerTex;
    glGenTextures(1, &lonerTex);
    glBindTexture(GL_TEXTURE_2D, lonerTex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, lonerImgW, lonerImgH, 0, GL_RGB, GL_UNSIGNED_BYTE, lonerData);
    stbi_image_free(lonerData);
    // ==========================================
    // 3. CREATE ONE SPACESHIP
    // ==========================================
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    // Size of one spaceship
    float spriteWidth = 0.09f;
    float spriteHeight = 0.21f;

    // Starting frame: FRAME 4 (index 3)
    float u0 = 3.0f / 7.0f;
    float u1 = 4.0f / 7.0f;

    // One rectangle with four vertices

    // Top right
    vertices.insert(vertices.end(), {
        spriteWidth / 2.0f, spriteHeight / 2.0f, 0.0f,
        1.0f, 1.0f, 1.0f,
        u1, 0.0f
    });

    // Bottom right
    vertices.insert(vertices.end(), {
        spriteWidth / 2.0f, -spriteHeight / 2.0f, 0.0f,
        1.0f, 1.0f, 1.0f,
        u1, 1.0f
    });

    // Bottom left
    vertices.insert(vertices.end(), {
        -spriteWidth / 2.0f, -spriteHeight / 2.0f, 0.0f,
        1.0f, 1.0f, 1.0f,
        u0, 1.0f
    });

    // Top left
    vertices.insert(vertices.end(), {
        -spriteWidth / 2.0f, spriteHeight / 2.0f, 0.0f,
        1.0f, 1.0f, 1.0f,
        u0, 0.0f
    });

    // Two triangles = one rectangle
    indices = {
        0, 1, 3,
        1, 2, 3
    };


    // ==========================================
    // 5. CREATE VAO, VBO AND EBO
    // ==========================================

    GLuint vao, vbo, ebo;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );


    // ==========================================
    // 6. VERTEX SHADER
    // ==========================================

    const char* vertexShaderSource = R"glsl(
        #version 330 core

        in vec3 position;
        in vec3 color;
        in vec2 texCoord;

        out vec3 Color;
        out vec2 TexCoord;

        uniform mat4 model;

        void main()
        {
            gl_Position = model * vec4(position, 1.0);

            Color = color;
            TexCoord = texCoord;
        }
    )glsl";


    // ==========================================
    // 7. FRAGMENT SHADER
    // ==========================================

    const char* fragmentShaderSource = R"glsl(
        #version 330 core

        in vec3 Color;
        in vec2 TexCoord;

        out vec4 outColor;

        uniform sampler2D ourTexture;

        void main()
        {
            vec4 texColor = texture(ourTexture, TexCoord);

            // Remove magenta background
            if (
                texColor.r > 0.95 &&
                texColor.g < 0.05 &&
                texColor.b > 0.95
            )
            {
                discard;
            }

            outColor = texColor * vec4(Color, 1.0);
        }
    )glsl";


    // ==========================================
    // 8. COMPILE SHADERS
    // ==========================================

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);

    GLint success;
    char infoLog[512];

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        std::cout << "Vertex shader error: "
                  << infoLog << std::endl;
        return -1;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        std::cout << "Fragment shader error: "
                  << infoLog << std::endl;
        return -1;
    }


    // ==========================================
    // 9. CREATE SHADER PROGRAM
    // ==========================================

    GLuint shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cout << "Shader linking error: "
                  << infoLog << std::endl;
        return -1;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


    // ==========================================
    // 10. CONFIGURE VERTEX ATTRIBUTES
    // ==========================================

    GLint posAttrib = glGetAttribLocation(shaderProgram, "position");

    glEnableVertexAttribArray(posAttrib);

    glVertexAttribPointer(
        posAttrib,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)0
    );

    GLint colAttrib = glGetAttribLocation(shaderProgram, "color");

    glEnableVertexAttribArray(colAttrib);

    glVertexAttribPointer(
        colAttrib,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    GLint texCoordAttrib = glGetAttribLocation(shaderProgram, "texCoord");

    glEnableVertexAttribArray(texCoordAttrib);

    glVertexAttribPointer(
        texCoordAttrib,
        2,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(6 * sizeof(float))
    );

    // CREATING BKG (VAO, VBO, EBO)

    float bgVertices[] = {
        // pozicija (x, y, z)    // boja (bijela)     // UV (u, v)
         1.0f,  1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    1.0f, 0.0f, // gore desno
         1.0f, -1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    1.0f, 1.0f, // dolje desno
        -1.0f, -1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    0.0f, 1.0f, // dolje lijevo
        -1.0f,  1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    0.0f, 0.0f  // gore lijevo
    };

    unsigned int bgIndices[] = {
        0, 1, 3,
        1, 2, 3
    };

    GLuint bgVao, bgVbo, bgEbo;
    glGenVertexArrays(1, &bgVao);
    glBindVertexArray(bgVao);

    glGenBuffers(1, &bgVbo);
    glBindBuffer(GL_ARRAY_BUFFER, bgVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bgVertices), bgVertices, GL_STATIC_DRAW);

    glGenBuffers(1, &bgEbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bgEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(bgIndices), bgIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(posAttrib);
    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(colAttrib);
    glVertexAttribPointer(colAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(texCoordAttrib);
    glVertexAttribPointer(texCoordAttrib, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    // ==========================================
    // SETING UP ROCK VERTICES
    // ==========================================

    float rockVertices[] = {
         1.0f, 1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    1.0f, 0.0f, // up-right
         1.0f, 0.0f, 0.0f,      1.0f, 1.0f, 1.0f,    1.0f, 1.0f, // down-right
         0.0f, 0.0f, 0.0f,      1.0f, 1.0f, 1.0f,    0.0f, 1.0f, // down-left
         0.0f, 1.0f, 0.0f,      1.0f, 1.0f, 1.0f,    0.0f, 0.0f  // up-left
    };

    unsigned int rockIndices[] = {
        0, 1, 3,
        1, 2, 3
    };

    GLuint rockVao, rockVbo, rockEbo;
    glGenVertexArrays(1, &rockVao);
    glBindVertexArray(rockVao);

    glGenBuffers(1, &rockVbo);
    glBindBuffer(GL_ARRAY_BUFFER, rockVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(rockVertices), rockVertices, GL_STATIC_DRAW);

    glGenBuffers(1, &rockEbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, rockEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(rockIndices), rockIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(posAttrib);
    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(colAttrib);
    glVertexAttribPointer(colAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(texCoordAttrib);
    glVertexAttribPointer(texCoordAttrib, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // ==========================================
    // 10d. CREATE UNIT QUAD FOR LONER (4x4 SPRITE SHEET)
    // ==========================================

    float lonerVertices[] = {
        // position (0..1)      // color (white)      // initial UV (frame 0: 0..0.25)
         1.0f, 1.0f, 0.0f,      1.0f, 1.0f, 1.0f,     0.25f, 0.0f,  // top right
         1.0f, 0.0f, 0.0f,      1.0f, 1.0f, 1.0f,     0.25f, 0.25f, // bottom right
         0.0f, 0.0f, 0.0f,      1.0f, 1.0f, 1.0f,     0.0f,  0.25f, // bottom left
         0.0f, 1.0f, 0.0f,      1.0f, 1.0f, 1.0f,     0.0f,  0.0f   // top left
    };

    unsigned int lonerIndices[] = {
        0, 1, 3,
        1, 2, 3
    };

    GLuint lonerVao, lonerVbo, lonerEbo;
    glGenVertexArrays(1, &lonerVao);
    glBindVertexArray(lonerVao);

    glGenBuffers(1, &lonerVbo);
    glBindBuffer(GL_ARRAY_BUFFER, lonerVbo);
    // GL_DYNAMIC_DRAW because UV coordinates update for sprite-sheet animation
    glBufferData(GL_ARRAY_BUFFER, sizeof(lonerVertices), lonerVertices, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &lonerEbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lonerEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(lonerIndices), lonerIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(posAttrib);
    glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(colAttrib);
    glVertexAttribPointer(colAttrib, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(texCoordAttrib);
    glVertexAttribPointer(texCoordAttrib, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));


    // ==========================================
    // 11. SET SHADER UNIFORMS
    // ==========================================

    glUseProgram(shaderProgram);

    GLint textureLocation = glGetUniformLocation(
        shaderProgram,
        "ourTexture"
    );

    glUniform1i(textureLocation, 0);

    // Identity matrix: no rotation or movement
    glm::mat4 model = glm::mat4(1.0f);

    GLint modelLocation = glGetUniformLocation(
        shaderProgram,
        "model"
    );

    glUniformMatrix4fv(
        modelLocation,
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );


    // ==========================================
    // 12. MAIN RENDER LOOP
    // ==========================================

    SDL_Event windowEvent;
    bool running = true;
    
    // Time measurement
    Uint64 previousTime = SDL_GetTicks();

    // How long the key has been held
    float heldTime = 0.0f;

    // Current direction
    int direction = 0;
    
    
    // Spaceship movement
    float positionX = 0.0f;
    float positionY = 0.0f;

    // Movement speed
    float movementSpeed = 0.5f;
    // ======================================================
    // . 
    // ======================================================
    glm::mat4 ortho = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, -1.0f, 1.0f);
    float leftRockX = 0.0f;
    float leftRockY = 300.0f;
    float leftRockW = 220.0f;   
    float leftRockH = 152.0f;
    float leftRockSpeed = 120.0f; 
    float rightRockX = 600.0f;  
    float rightRockY = 600.0f;
    float rightRockW = 200.0f;  
    float rightRockH = 112.0f;
    float rightRockSpeed = 200.0f;
    // ======================================================
    // . RANDOM NUMBER GENERATOR FOR Y POSITION OF LONER ASSET
    // ======================================================
    std::mt19937 rng(std::random_device{}());
    float lonerW = 64.0f;
    float lonerH = 64.0f;
    std::uniform_real_distribution<float> lonerYDist(0.0f, 600.0f - lonerH);

    float lonerX = -lonerW;          // Start just outside the left edge
    float lonerY = lonerYDist(rng);  // Initial random Y inside the 600px viewport
    float lonerSpeed = 180.0f;       // Horizontal speed in pixels per second

    // Loner 4x4 sprite-sheet animation state (16 frames)
    int lonerFrame = 0;
    float lonerAnimTimer = 0.0f;
    float lonerFrameDuration = 0.08f;
    
    while (running)
    {
        while (SDL_PollEvent(&windowEvent))
        {
            if (windowEvent.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }
        
        // ==========================================
        // DELTA TIME
        // ==========================================

        Uint64 currentTime = SDL_GetTicks();

        float deltaTime = (currentTime - previousTime) / 1000.0f;

        previousTime = currentTime;


        // ==========================================
        // KEYBOARD INPUT
        // ==========================================

        const bool* keys = SDL_GetKeyboardState(nullptr);
        
        // ==========================================
        // VERTICAL MOVEMENT - W / S
        // ==========================================

        // Move up
        if (keys[SDL_SCANCODE_W])
        {
            positionY += movementSpeed * deltaTime;
        }

        // Move down
        if (keys[SDL_SCANCODE_S])
        {
            positionY -= movementSpeed * deltaTime;
        }

        // Keep spaceship inside screen
        if (positionY > 0.89f)
        {
            positionY = 0.89f;
        }

        if (positionY < -0.89f)
        {
            positionY = -0.89f;
        }
        
        // Horizontal movement

        if (keys[SDL_SCANCODE_A])
        {
            positionX -= movementSpeed * deltaTime;
        }

        if (keys[SDL_SCANCODE_D])
        {
            positionX += movementSpeed * deltaTime;
        }

        int newDirection = 0;

        if (keys[SDL_SCANCODE_A])
        {
            newDirection = -1;
        }
        else if (keys[SDL_SCANCODE_D])
        {
            newDirection = 1;
        }
        
        // Screen boundaries

        if (positionX > 0.89f)
            positionX = 0.89f;

        if (positionX < -0.89f)
            positionX = -0.89f;


        // ==========================================
        // MEASURE HOLDING TIME
        // ==========================================

        if (newDirection != direction)
        {
            heldTime = 0.0f;
            direction = newDirection;
        }

        if (direction != 0)
        {
            heldTime += deltaTime;
        }
        else
        {
            heldTime = 0.0f;
        }


        // ==========================================
        // SELECT SPRITE FRAME
        // ==========================================

        // Default: Frame 4
        int currentFrame = 3;

        // How far the spaceship tilts
        int step = 0;

        if (heldTime >= 0.15f)
        {
            step = 3;
        }
        else if (heldTime >= 0.10f)
        {
            step = 2;
        }
        else if (heldTime >= 0.05f)
        {
            step = 1;
        }

        // Select left or right frame
        if (direction == -1)
        {
            currentFrame = 3 - step;
        }
        else if (direction == 1)
        {
            currentFrame = 3 + step;
        }


        // ==========================================
        // UPDATE TEXTURE COORDINATES
        // ==========================================

        float u0 = (float)currentFrame / 7.0f;
        float u1 = (float)(currentFrame + 1) / 7.0f;

        vertices[6]  = u1;
        vertices[14] = u1;
        vertices[22] = u0;
        vertices[30] = u0;


        // Update VBO
        glBindBuffer(GL_ARRAY_BUFFER, vbo);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            vertices.size() * sizeof(float),
            vertices.data()
        );

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // --- 1. Prvo nacrtaj statičnu pozadinu (nakon glClear!) ---
        glm::mat4 bgModel = glm::mat4(1.0f);
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(bgModel));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, bgTexture);

        glBindVertexArray(bgVao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


        // --- 1b. Pomakni i nacrtaj Parallax kamenje (između pozadine i broda) ---
        leftRockY -= leftRockSpeed * deltaTime;
        if (leftRockY < -leftRockH) { // tek kad u potpunosti napusti dno (y = 0)
            leftRockY = 600.0f;       // vrati iznad gornjeg ruba
        }

        rightRockY -= rightRockSpeed * deltaTime;
        if (rightRockY < -rightRockH) { // tek kad u potpunosti napusti dno (y = 0)
            rightRockY = 600.0f;        // vrati iznad gornjeg ruba
        }

        glBindVertexArray(rockVao);

        // Crtanje lijevog kamenja
        glm::mat4 leftRockModel = ortho
            * glm::translate(glm::mat4(1.0f), glm::vec3(leftRockX, leftRockY, 0.0f))
            * glm::scale(glm::mat4(1.0f), glm::vec3(leftRockW, leftRockH, 1.0f));
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(leftRockModel));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, rocksLeftTex);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Crtanje desnog kamenja
        glm::mat4 rightRockModel = ortho
            * glm::translate(glm::mat4(1.0f), glm::vec3(rightRockX, rightRockY, 0.0f))
            * glm::scale(glm::mat4(1.0f), glm::vec3(rightRockW, rightRockH, 1.0f));
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(rightRockModel));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, rocksRightTex);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

                // --- 1c. Update and draw Loner enemy (left-to-right with random Y respawn) ---
        lonerX += lonerSpeed * deltaTime;
        if (lonerX > 800.0f) { // Fully exited the right edge of the 800px viewport
            lonerX = -lonerW;         // Respawn just outside the left edge
            lonerY = lonerYDist(rng); // Assign a new random Y coordinate
        }

        // Advance 4x4 sprite-sheet animation (16 frames total)
        lonerAnimTimer += deltaTime;
        if (lonerAnimTimer >= lonerFrameDuration) {
            lonerAnimTimer -= lonerFrameDuration;
            lonerFrame = (lonerFrame + 1) % 16;

            int col = lonerFrame % 4;
            int row = lonerFrame / 4;
            float lu0 = col / 4.0f;
            float lu1 = (col + 1) / 4.0f;
            float lv0 = row / 4.0f;
            float lv1 = (row + 1) / 4.0f;

            // Update UV coordinates for all 4 vertices
            lonerVertices[6]  = lu1; lonerVertices[7]  = lv0; // top right
            lonerVertices[14] = lu1; lonerVertices[15] = lv1; // bottom right
            lonerVertices[22] = lu0; lonerVertices[23] = lv1; // bottom left
            lonerVertices[30] = lu0; lonerVertices[31] = lv0; // top left

            glBindBuffer(GL_ARRAY_BUFFER, lonerVbo);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(lonerVertices), lonerVertices);
        }

        // Draw Loner using orthographic projection in pixel coordinates
        glm::mat4 lonerModel = ortho
            * glm::translate(glm::mat4(1.0f), glm::vec3(lonerX, lonerY, 0.0f))
            * glm::scale(glm::mat4(1.0f), glm::vec3(lonerW, lonerH, 1.0f));
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(lonerModel));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, lonerTex);

        glBindVertexArray(lonerVao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // --- 2. Zatim nacrtaj svemirski brod preko pozadine ---
        // Create model matrix
        glm::mat4 model = glm::mat4(1.0f);

        // Move spaceship vertically
        model = glm::translate(
            model,
            glm::vec3(positionX, positionY, 0.0f)
        );

        // Send updated matrix to GPU
        glUniformMatrix4fv(
            modelLocation,
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );
        
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        glBindVertexArray(vao);

        // Draw all seven spaceships
        // 7 spaceships x 6 indices = 42 indices
        glDrawElements(
            GL_TRIANGLES,
            6,
            GL_UNSIGNED_INT,
            0
        );

        SDL_GL_SwapWindow(window);
    }


    // ==========================================
    // 13. CLEAN UP
    // ==========================================

    glDeleteTextures(1, &texture);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);

    // Bkg clean-up
    glDeleteTextures(1, &bgTexture);
    glDeleteVertexArrays(1, &bgVao);
    glDeleteBuffers(1, &bgVbo);
    glDeleteBuffers(1, &bgEbo);

    // Parallax rocks clean-up
    glDeleteTextures(1, &rocksLeftTex);
    glDeleteTextures(1, &rocksRightTex);
    glDeleteVertexArrays(1, &rockVao);
    glDeleteBuffers(1, &rockVbo);
    glDeleteBuffers(1, &rockEbo);

    // Loner enemy clean-up
    glDeleteTextures(1, &lonerTex);
    glDeleteVertexArrays(1, &lonerVao);
    glDeleteBuffers(1, &lonerVbo);
    glDeleteBuffers(1, &lonerEbo);

    glDeleteProgram(shaderProgram);

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
