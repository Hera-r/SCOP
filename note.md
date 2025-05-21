# Word Note
Whenever = A Chaque fois
throughout = Ensemble de/ Tout au long
bind = lier / relier


# for exec build_glfw.sh
chmod +x build_glfw.sh
./build_glfw.sh

# install glad
apres l'execution de build_glfw, il faut installer glad, pour ca il faut aller sur le site:
* https://glad.dav1d.de/ 
- et choisir les conf suivante:
Language: C/C++ 
Specification: OpenGL
API: gl 3.3 > 
Profile: Core
Options: cocher Generate a loarder seulement.
Apres tu fais generate.

une fois c'est fait on decompress le .zip
dans le dossier include il y a deux dossier, glad et KHR
maintenant il faut les mettres dans /glfw/include.
prendre le ficheir glad.c et le faire compiler avec mes fichier .cpp

apres tu fais juste 
 #include <glad/glad.h> dans ton main.c, il faut qu'il soit devant GLFW 
ex: 
 #include <glad/glad.h>
 #include <GLFW/glfw3.h>

# OpenGL
-L a valeur du coordonne dans openGL varie toujours entre -1.0 et 1.0

Apres avoir fait les data des vertexes, il faut creer une memoire sur la GPU pour stocker les data du vertexe.
Et pour gerer cette memoire on utilise le "vertex buffer objects (VBO) qui est capable de stocker un grand
nombre de vertexes dans la memoiredu GPU.
Une fois que les data sont dans la memoire du GPU, le shader peut avoir acces instantanement aux vertexes, qui fera que ca soit
extremement rapide.
Le type de buffer object de vertex est GL_ARRAY_BUFFER.
OpenGL permet de relier plusieurs buffers en une seule fois tant qu'ils ont different type de buffer.
pour bind buffer glBindBuffer(GL_ARRAY_BUFFER, VBO);
Une fois qu'on a fait relier le GL_ARRAY_BUFFER, maintenant on peut copier les data vertexes dans notre buffer memory
en utilisant la fonction glBufferData().

Maintenant il faut creer le Shader, pour le faire il y a le code core de shader, une fois que c'est, on stock le code de shader dans
un "const char" 
pour creer le  shader object dans openGL il faut utiliser la fonction glCreateShader(GL_VERTEX_SHADER) et lui passer le type GL_VERTEX_SHADER;
la prochaine etape c'est d'attacher le shader source code sur le shader object.
[faire la meme chose pour Shader FRAGEMENT mais avec le type GL_FRAGMENT_SHADER]

# Shader program
Shader program va lier les versions de shader en combiner.
 (la suite sur Hello Triangle -> glLinkProgram)


Le shema:
le VBO(Vertex Buffer Object) stocker la data brut float[] dans la memoire du GPU
La VAO(Vertex Array Object) enregistre les regles de lecture du VBO.
 * Schéma complet
 [ float[] ] → copie → [ VBO GPU ]
                            ⬇️
                    [ VAO : "lis 3 floats" ]
                            ⬇️
                    [ Vertex Shader ]
                            ⬇️
                    [ Fragment Shader ]
                            ⬇️
                    [ Écran : Triangle ]

