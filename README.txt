Este programa muestra un Menú Principal al abrirlo el cual da la opción de: 1. Iniciar juego, 2. Partida rápida y 0. Salir, es importante solo ingresar el número y apretar enter.

Para la opción 1, se ejecuta el juego de forma normal con una cantidad de rondas indeterminada a menos que el jugador ingrese 0 cuando se le de la oportunidad entre rondas para volver al Menú Principal.

Para la opción 2, se pregunta la cantidad de rondas que se ejecutaran automáticamente y se mostrará lo ocurrido en ellas.

Observaciones: 

-El tablero impreso muestra X y 0, X es donde hay un topo y 0 es donde hay agujeros vacíos, si es que al apuntarle a un topo donde hay una X pero pasa que el programa no marcó como golpeado, es porque en esa ronda el topo tenía 1 de vida y se desapareció justo, simulando el juego real.


-Cada ronda/ciclo le quita 1 de vida a los topos.

-Hay rondas donde no hay topos asomados y hay que seguir avanzando ingresando coordenadas hasta que se asomen mostrando una X en el tablero.

-El tablero 2 de sus lados tiene puestos unos números, estos son los ejes x e y para tener un apoyo visual de donde apuntar.

Para ejecutar:
Abrir terminal o consola en la carpeta donde se encuentra main.c, escribir make y apretar enter, luego en consola/terminal escribir ./TopoKiller y apretar enter, el programa ya debe estar funcionando.
