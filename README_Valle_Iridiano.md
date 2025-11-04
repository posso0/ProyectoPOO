# 🌿 Las Cicatrices del Valle Iridiano

## 📘 Descripción del Proyecto
**Propósito del sistema:**  
Simular un ecosistema llamado *Valle Iridiano* donde conviven tres tipos de entidades: **Raíces (R)**, **Chispas (C)** y **Albos (A)**.  
Cada entidad tiene comportamientos únicos y evoluciona en un mundo representado como una cuadrícula.

**Problema que resuelve:**  
El sistema permite estudiar e implementar principios de la **Programación Orientada a Objetos (POO)**, el **manejo de memoria dinámica** y la **persistencia de datos** con archivos JSON. Además, genera un entorno donde se pueden observar interacciones autónomas entre entidades.

**Usuarios objetivo:**  
Estudiantes de ingeniería y desarrolladores que deseen aprender o practicar conceptos de POO, estructuras dinámicas y simulaciones en C++.

---

## 🧑‍💻 Manual del Usuario

### Funcionalidades principales
- Crear un nuevo mundo con entidades iniciales (2 raíces, 2 chispas y 3 albos).
- Cargar un mundo previamente guardado desde un archivo JSON.
- Simular **10 ciclos** de evolución, donde cada entidad actúa de acuerdo con su tipo.
- Guardar automáticamente el estado del mundo al finalizar.

### Casos de uso
1. **Iniciar un nuevo mundo:** el sistema genera entidades aleatorias y ejecuta 10 ciclos.
2. **Cargar mundo existente:** permite continuar la simulación desde un archivo `.json` anterior.

### Instrucciones paso a paso
1. Ejecutar el programa.
2. Seleccionar una de las dos opciones:  
   - `1. Crear nuevo mundo`  
   - `2. Cargar mundo existente`
3. Si eliges crear un nuevo mundo, el programa solicitará un nombre (por ejemplo: `mundo1`).
4. El sistema simulará 10 ciclos y mostrará el estado del mundo en consola.
5. Al finalizar, el archivo se guardará automáticamente como `mundo1.json`.

---

## 🛠️ Instrucciones de compilación y ejecución

### 1. Clonar el repositorio
```bash
git clone https://github.com/tu_usuario/Proyecto.git
cd Proyecto
```

### 2. Dependencias
Este proyecto utiliza la librería JSON de **nlohmann**, disponible gratuitamente.  
Descárgala desde: [https://github.com/nlohmann/json](https://github.com/nlohmann/json)  
Luego, coloca el archivo `json.hpp` dentro de la carpeta raíz del proyecto.

### 3. Compilar (usando g++)
```bash
g++ main.cpp -std=c++20 -o ValleIridiano
```

### 4. Ejecutar
```bash
./ValleIridiano
```

---

## 🗂️ Estructura del código fuente

```
Proyecto/
│
├── main.cpp        # Archivo principal con la lógica del programa
├── json.hpp        # Librería para manejar JSON (persistencia)
├── mundos/         # Carpeta donde se guardan los mundos generados
│   ├── mundo1.json
│   └── mundo2.json
└── README.md       # Documento actual con toda la información del proyecto
```

### Clases principales

| Clase     | Descripción |
|------------|-------------|
| **Entidad** | Clase base abstracta que define posición, tipo y estado de vida. |
| **Raiz** | Entidad estática que puede ser destruida por chispas. |
| **Chispa** | Entidad móvil que se desplaza aleatoriamente y puede eliminar raíces. |
| **Albo** | Entidad que puede expandirse hacia posiciones adyacentes. |

---

## 👤 Autoría

**Nombre completo:** Esteban Posso Orozco  
**Fecha:** 04/11/2025  
**Institución:** Pontificia Universidad Javeriana  
**Asignatura:** Programación Orientada a Objetos

---

