# 🥝 KiwiLingo - Aprende Idiomas Jugando

Bienvenido a **KiwiLingo**, una aplicación interactiva de consola desarrollada en C++ que gamifica el aprendizaje de idiomas (Inglés y Alemán). Este proyecto demuestra el uso de Programación Orientada a Objetos (POO), Estructuras de Datos Genéricas y Algoritmos de Ordenamiento Avanzados.

---

## 🚀 Características Principales

* **Gamificación:** Gana Puntos de Experiencia (EXP) y Monedas (Kiwis) al responder correctamente los ejercicios.
* **Sistema de Energía:** Cada lección consume energía. ¡Usa tus Kiwis en la tienda para comprar Energía Infinita!
* **Ranking Dinámico:** Visualiza a los mejores estudiantes usando algoritmos de ordenamiento avanzados (MergeSort, QuickSort, ShellSort).
* **Persistencia de Datos:** Todo tu progreso, medallas y monedas se guardan automáticamente para tu próxima sesión.
* **Interfaz Gráfica en Consola:** Arte ASCII personalizado, uso de colores ANSI y navegación 100% por teclado.

---

## 🛠️ Instrucciones de Compilación e Instalación

Para que el arte ASCII y los colores se visualicen correctamente en la consola, sigue estos pasos:

1. Clona este repositorio y abre la solución en **Visual Studio (C++)**.
2. Asegúrate de que los archivos de texto de las lecciones (`EN_Leccion_1.1.txt`, etc.) y `Personas.txt` estén en la misma carpeta que el archivo ejecutable.
3. **Importante para Visual Studio:** El programa requiere que la consola lea formato UTF-8. Asegúrate de compilar el archivo usando la codificación UTF-8 para evitar caracteres extraños en los bordes y menús.
4. Compila y ejecuta el programa (`F5`).

---

## 🎮 Cómo usar el programa (Manual de Usuario)
![Registro](imagen/INICIO_LOGO.png)
La navegación de KiwiLingo está diseñada para ser intuitiva y fluida. 
![Menu](imagen/MENU_REGISTRO.png)
### 1. Navegación Básica
* Usa las **Flechas del teclado (Izquierda `<-` y Derecha `->`)** o **(Arriba y Abajo)** para moverte entre las opciones de los menús.
* Presiona **`ENTER`** para confirmar tu selección.
* Presiona **`ESC`** para retroceder o salir de un menú.
* Presiona **`ESPACIO`** para regresar en el menú de aprendizaje.

### 2. Inicio de Sesión y Registro
* Al iniciar, puedes registrar un usuario nuevo. Se te pedirá elegir qué idioma deseas aprender (Inglés, Alemán o Ambos).
![CrearCuenta](imagen/CREAR CUENTA.png)
* Si ya tienes una cuenta, simplemente ingresa tus credenciales. Los datos son validados desde el archivo `Personas.txt`.
![IniciarSesion](imagen/INICIAR_SESION.png)
* *Nota:* Si el archivo está vacío, el sistema inyectará automáticamente 50 usuarios de prueba para que puedas probar los filtros del Ranking.

### 3. El Menú Principal
Una vez dentro, tendrás 5 pestañas principales:

* 📖 **APRENDER:** El núcleo del juego. Navega por los niveles (Idioma -> Unidad -> Lección). Cada lección cuesta 8 de Energía. Responde con `a`, `b` o `c`. Los fallos se mandan a una ronda de repaso al final.
![Aprender](imagen/APRENDER.png)
![eJERCICIO BIEN](imagen/EJERCICIO_GOOD.png)
![EJERCICIO MAL](imagen/EJERCICIO_BAD.png)
   * Cuando haces algun ejercicio mal, te sale al final de la lección el repaso de ese ejercicio.
![REPASO](imagen/REPASO.png)
* 🏆 **RANKING:** Mira el Top 5 de usuarios.
  ![Aprender](imagen/RANKING.png)
    * Presiona `7` en esta pantalla para entrar a las **Listas Personalizadas**, donde podrás filtrar a los usuarios usando las flechas direccionales para paginar los resultados.
![lISTA](imagen/LISTAR_MENU.png)
![LISTA ALEATORIO](imagen/LISTAR_ALEATORIO.png)
![LISTA ORDEN ALFABETICO](imagen/LISTAR_ORDEN_ALF.png)

* 🛒 **TIENDA:** Revisa tu saldo de Kiwis. Presiona la tecla `8` para comprar Energía Infinita por 10 Kiwis.
![TIENDA](imagen/TIENDA.png)
* 👤 **PERFIL:** Visualiza tus estadísticas personales, tu experiencia total y las **Medallas** que has desbloqueado en tus cursos.
![PERFIL](imagen/PERFIL.png)
* 🚪 **CERRAR SESIÓN:** Guarda tu progreso de forma segura y regresa a la pantalla de inicio.
![CERRAR_SESION](imagen/CERRAR_SESION.png)
![CERRAR_SESION](imagen/AGRADECIMIENTO_EXIT.png)
---

## 🧠 Arquitectura y Tecnología

Este proyecto cumple con altos estándares académicos de Estructuras de Datos:
* **POO:** Implementación de 16 clases separando la lógica visual (`InterfazConsola`), reglas de negocio (`Tienda`, `Progreso`) y entidades (`Persona`, `Leccion`, `Curso`).
* **Estructuras propias (Templates):** `ListaDoble<T>` (para los usuarios), `Pila<T>` (para el historial de ventanas) y `Cola<T>` (para la gestión de ejercicios).
* **Algoritmos de Ordenamiento:** `MergeSort`, `QuickSort` y `ShellSort` aplicados dinámicamente mediante funciones Lambda.

---

## 👨‍💻 Autores / Desarrolladores

* **Abril Abigail Cirineo Sanchez** - [GitHub](https://github.com/MSato-03)
* **Elem Neyer Morales Penadillo** - [GitHub](https://github.com/neyer-h21)
* **Matheo Fabian Anthony Astudillo Oliva** - [GitHub](https://github.com/Chenky08)

*Desarrollado para el curso de Estructura de Datos Avanzados (2026-1).*
