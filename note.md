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
