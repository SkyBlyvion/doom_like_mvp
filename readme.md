# Toolchain de base
sudo apt install -y build-essential git cmake

# Dépendances système nécessaires à raylib (X11, OpenGL, audio…)
sudo apt install -y \
  libasound2-dev mesa-common-dev libx11-dev libxrandr-dev \
  libxi-dev xorg-dev libgl1-mesa-dev libglu1-mesa-dev

mkdir -p doom_like_mvp/src
cd doom_like_mvp

# Créer 
CMakeLists.txt
src/main.cpp

# Executer
mkdir -p build
cd build

# Génération avec CMake (téléchargera raylib si nécessaire)
cmake ..

# Compilation
cmake --build .

# Lancer le jeu
./doom_like
