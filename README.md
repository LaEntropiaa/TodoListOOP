# TodoList
Es una sencilla aplicacion grafica de manejo de tareas, utiliza Qt como front-end y sqlite para el backend (persistencia de datos). Utiliza xmake como build system asi como distintas librerias de sus respositorios para permitir el correcto funcionamiento.

## ¿Como usar?
Descarga xmake en https://xmake.io/

Luego corre el comando

```
xmake run
```

con ese comando el ejecutable deberia compilarse en unos minutos (principalmente por las dependencias de Qt). Cualquier problematica porfavor abra un issue para poder parchearlo.

## Funcionalidades
- Operaciones CRUD para tareas
- Persistencia de estado de tareas con sqlite3
- Clasificacion automatica de tareas
- Manejo de cuentas
- Encriptacion de contraseñas con libsodium(Argon2)
- Exportacion de tareas a CSV

## Diseño
Principalmente son 3 areas,Base de datos, Manejo de tareas, UI. Se podria entender que cada parte es una capa, UI compone en si el estado de la aplicacion, utiliza listas que heredan de ListaTarea para clasificar automaticamente las tareas y despues hace un query hacia disco con sqlite. Es un diseño por capas que refleja bastante la propagacion natural de datos en un sistema operativo por ejemplo.

De manera general se eligio manejar errores con std::except y valores opcionales con std::optional, como equipo, nos parece mucho mas util y claro tratar con errores como valores en vez de excepciones que rompen el flujo del programa de una manera poco natural. Esta eleccion de diseño se relfeja en como cualquier operacion como añadir una tarea, borrar una o acceder a una, retorna el error correspondiente y la UI se encarga de manejarlo.

La base de datos sigue un esquema simple, tabla de usuarios, contraseñas (por hash) y tareas, la clase DataBase solo mantiene una conexion activa, al iniciar comprueba que la base de datos exista y sea correcta. Todas las operaciones se realizan de manera atomica y evitan inyeccion SQL con el uso de sqlite3.

La clase Tarea y ListaTarea definen el manejo de tareas en memoria principal en tiempo de ejecucion asi como la calsificacion automatica de tareas para la UI. ListaTarea provee la interfaz para el resto de clases Tarea y estas hacen override para definir sus propias funciones de ordenamiento y clasificacion.

La UI sigue la filosofia de Qt, hereda de clases para definir widgets, por ejemplo, el widget que hace las tareas hereda de QFrame para añadir funcionalidad de boton a todo el widget. Asi se definen todos los botones y ventanas de la interfaz. En cuanto el estilo se maneja con el formato .qss de Qt para evitar definir constantes en los codigo.

Se mantiene todo en principalmente 3 archivos, esto para facilitar la comprension pero la parte de Tareas y UI se podrian repartir facilmente en multiples archivos.
