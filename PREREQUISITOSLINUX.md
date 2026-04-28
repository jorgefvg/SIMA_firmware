## 🔧 Requisitos previos

Para comenzar a trabajar con este proyecto en C para STM32, es necesario instalar las siguientes herramientas:

---

### 1. **Clang-Format**

- Descarga **Clang-Format** desde repositorios oficiales desde una terminal:
  ```
  sudo apt update
  sudo apt install clang-format
  ```
  Nota: En este proyecto se utilizo la version "18.1.3"
- Se recomienda instalar la extensión de **VS Code**:
  **Clang-Format** — desarrollada por *Xaver Hellauer*.
  Esta extensión permite aplicar formato automáticamente al guardar los archivos fuente.

---

### 2. **Pre-commit**

- Para usar **pre-commit** en Linux es necesario tener instalados **Python 3**, **pip** y **Git**.
  ```
  sudo apt update
  sudo apt install git
  sudo apt install python3 python3-pip
  ```
  Nota: En este proyecto se instalaron las versiones: "Python 3.12.3, pip 24.0 y git 2.43.0"
- Luego, desde la terminal, instala pre-commit con "pip3 install pre-commit" o "sudo apt install pre-commit"
- En este proyecto se utilizó la versión pre-commit 3.6.2.
- También se recomienda instalar la extensión de VS Code:
  GitHub Actions, para ejecutar automáticamente los hooks de pre-commit cada vez que se haga un pull request a la rama main.

---

### 3. **Doxygen**

- Descarga e instala Doxygen desde su repositorio: [hhttps://github.com/doxygen/doxygen/releases](https://github.com/doxygen/doxygen/releases) o utilizando el comando "wget https://www.doxygen.nl/files/doxygen-1.15.0.linux.bin.tar.gz" para descargarlo en tu pc (por ejemplo en descargas).
Una vez descargado el archivo, ejecuta lo siguiente desde una terminal:
  ```
  tar -xzf doxygen-1.15.0.linux.bin.tar.gz
  cd doxygen-1.15.0
  sudo make install
  ```
  Nota: para este proyecto es importante contar con la version "1.15.0" de doxygen.
- En VS Code se puede utilizar la extensión:
  Doxygen Documentation Generator — desarrollada por Christoph Schlosser, que facilita la creación de comentarios compatibles con Doxygen.
- En el archivo doxyfile se pueden cambiar las configuraciones de como queremos la documentacion, por ejemplo lo que mas nos interesa es las opciones de documentacion:
  Le indicamos en que carpeta queremos que se genere la documentacion, para esto hay que crear una carpeta de forma local en la pc, como por ejemplo:
  OUTPUT_DIRECTORY       = build/doc
  Le indicamos en que carpetas se encuentra el codigo a documentar
  - INPUT                  = Drivers/API/Inc
  Le indicamos que carpetas o archivos se deben de excluir en la generacion de la documentacion
  - EXCLUDE                = build
  Entre otras opciones mas revisar el archivo doxifile y cambiar lo que sea necesario.
---

### 4. **Ceedling**
Para realizar testing unitario se utiliza la herramienta Ceedling.

Instalación:

Ejecuta los siguientes comandos dentro de la terminal bash:
- Instalación de Ruby (requerido por Ceedling) y Gcovr (para reportes de cobertura)
  ```
  sudo apt-get install ruby gcovr
  ```  
- Instalación de Ceedling mediante RubyGems
  ```
  sudo gem install ceedling
  ```
Dentro del repositorio, puedes crear un nuevo proyecto de Ceedling de dos formas:
- Crear un proyecto en una nueva carpeta:
  ```
  ceedling new "nombre_carpeta"
  ```
- Crear el proyecto en la carpeta actual:
  ```
  ceedling new .
  ```
- Estos comandos generan automáticamente las carpetas y archivos por defecto:
  ```
  |--src/
  |
  |--test/support/
  |
  |--project.yml
  ```
Nota importante: en este repositorio ya existe el archivo project.yml, por lo que no es necesario crear un nuevo proyecto Ceedling. Simplemente coloca tus archivos de prueba dentro de la carpeta test/ — no deben crearse en otra ubicación. Tambien es importante revisar que dentro de la carpeta support se cree un archivo llamado .gitkeep (este archivo queda vacio), esto para que la carpeta test se guarde en el repo.

---

### 5. **PlantUML**
Es una herramineta para generar diagramas UML apartir de texto.
Se necesita tener instalado Java para generar los diagramas de UML con PlantUML.
- Descargar [plantuml.jar](https://plantuml.com/es/download#google_vignette) y guardalo en una carpeta.
En este proyecto se instalo la version plantuml-1.2026.2.jar.
- En el archivo doxyfile debemos de agregar la ruta en donde guardamos el archivo plantuml.jar, por ejemplo:
  PLANTUML_JAR_PATH      = /home/jorge/Escritorio/plantuml-1.2026.2.jar

---
