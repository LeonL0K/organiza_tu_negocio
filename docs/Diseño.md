# Documento de Diseño - Sistema de Inventario y Punto de Venta (v1.0)

## 1. Objetivo General
Crear una aplicación de escritorio en C++ para negocios pequeños y medianos (como papelerías) que integre la gestión de inventario y el punto de venta (cajero) en un solo programa, permitiendo al dueño o vendedor controlar su negocio desde una computadora.

## 2. Requisitos Funcionales (¿Qué hace la Versión 1.0?)

- **Configuración Inicial:** 
  - Al ejecutar el programa por primera vez, se solicitará el nombre del negocio y se guardará en un archivo de configuración.
  - En ejecuciones posteriores, el programa saludará mostrando el nombre del negocio.

- **Módulo de Inventario:**
  - **Agregar producto:** El usuario ingresará nombre, precio y cantidad inicial. El sistema asignará un ID numérico automáticamente.
  - **Listar productos:** Mostrará todos los productos registrados en formato de tabla (ID, Nombre, Precio, Stock).
  - **Buscar producto:** Permitirá buscar por nombre (coincidencia parcial) y mostrar sus datos.
  - **Eliminar producto:** El usuario ingresará el ID del producto para borrarlo del sistema.

- **Módulo de Cajero (Venta):**
  - El usuario seleccionará un producto por su ID.
  - Ingresará la cantidad deseada.
  - El sistema verificará si hay suficiente stock. Si lo hay, restará la cantidad vendida, calculará el total a pagar (precio * cantidad) y lo mostrará en pantalla. Si no hay stock, mostrará un mensaje de error.

- **Persistencia de Datos:**
  - Guardar automáticamente todos los productos en un archivo de texto (`inventario.txt`) al salir del programa.
  - Cargar automáticamente los datos desde el archivo al iniciar el programa.

## 3. Modelo de Datos (Estructura del Programa)

Usaremos Programación Orientada a Objetos (POO) con dos clases principales:

- **Clase `Producto`:**
  - Atributos: `int id`, `std::string nombre`, `double precio`, `int stock`.
  - Métodos: Constructor, Getters y Setters.

- **Clase `Inventario`:**
  - Atributos: `std::vector<Producto> productos`, `std::string nombreNegocio`.
  - Métodos: 
    - `agregarProducto()`: Añade un nuevo producto al vector.
    - `listarProductos()`: Muestra todos los productos.
    - `buscarProducto()`: Busca por nombre.
    - `eliminarProducto()`: Borra por ID.
    - `realizarVenta()`: Busca por ID, verifica stock y descuenta.
    - `guardarArchivo()`: Escribe los datos en `inventario.txt`.
    - `cargarArchivo()`: Lee los datos desde `inventario.txt`.

## 4. Requisitos No Funcionales (Calidad y Arquitectura)

- **Lenguaje:** C++ Moderno (Estándar C++17).
- **Estructura de Carpetas (Modularidad):**
  ```text
  /include   → Contendrá los archivos de cabecera (.h)
  /src       → Contendrá los archivos de implementación (.cpp)
  /docs      → Contendrá este documento (DISEÑO.md)