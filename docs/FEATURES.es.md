# Funciones de ViceX (2.2.3)

Todas las opciones del menú de ViceX, página a página, con su línea de ayuda. Generado a partir del menú por `tools/dev/vicex-features.cpp`: no lo edites a mano. Qué opciones están verificadas en cada host está en [docs/v2/08-compatibility.md](v2/08-compatibility.md).

- **Buscar** (acción): Escribe parte de un nombre para encontrar cualquier opción

## Jugador

- **Modo dios** (activable): No te pueden herir ni matar
- **Nunca buscado** (activable): Borra tu nivel de búsqueda en cuanto aparece
- **Nivel de búsqueda** (selección): Izquierda y derecha cambian tus estrellas al instante
- **Curar y blindaje** (acción): Restaura toda la salud y el blindaje
- **Limpiar** (acción): Quita la sangre, la suciedad y el agua de tu personaje
- **Arreglarlo todo** (acción): Te cura, quita las estrellas y endereza y repara tu vehículo; pulsa K para darle una tecla

### Movimiento

- **Nunca caer** (activable): Te mantienes en pie al recibir golpes o caídas
- **Resistencia ilimitada** (activable): Corre, nada y pedalea sin cansarte
- **Supersalto** (activable): Salta mucho más alto
- **Correr rápido** (activable): Corre más rápido a pie
- **Nadar rápido** (activable): Nada más rápido
- **Aliento ilimitado** (activable): Quédate bajo el agua todo lo que quieras
- **Modo vuelo** (activable): Vuela hacia donde mira la cámara, atravesando paredes. Espacio o X sube, Ctrl o B baja, Mayús o A acelera
- **Altura del salto** (selección): Lo alto que te lanza el supersalto
- **Salto hacia delante** (activable): El supersalto te lanza tan lejos hacia delante como hacia arriba, hacia donde miras
- **Aterrizaje explosivo** (activable): El aterrizaje del supersalto provoca una explosión a tus pies, mayor cuanto más alto el salto
- **Sin gravedad** (activable): No caes
- **Sin colisión** (activable): Atraviesas paredes, vehículos y el suelo: úsalo con Modo vuelo
- **Salto en el aire** (activable): Vuelve a saltar en el aire para subir más
- **Tamaño** (selección): Lo grande que eres, de diminuto a gigante
- **Postura** (selección): Cómo te colocas; Seleccionar la aplica
- **Velocidad al correr** (selección): Lo rápido que te mueves a pie
- **Lanzarte al aire** (acción): Te lanza alto y hacia delante
- **Correr en interiores** (activable): Tu personaje corre dentro de edificios donde el juego te hace andar

### Defensas

- **Invisible** (activable): Tu personaje no se ve
- **Antibalas** (activable): Las balas no te hieren
- **Ignífugo** (activable): El fuego no te hiere
- **A prueba de explosiones** (activable): Las explosiones no te hieren
- **Sin daño por caídas ni choques** (activable): Las caídas y los choques no te hieren
- **A prueba de cuerpo a cuerpo** (activable): Los golpes y las armas cuerpo a cuerpo no te hieren
- **Regeneración rápida** (activable): Tu salud se recupera sola poco después de que te hieran
- **Constantes siempre llenas** (activable): Tus constantes se rellenan dos veces por segundo
- **Salud máxima** (selección): La salud máxima que puedes tener, y te cura hasta ella; Seleccionar la aplica
- **Habilidad especial ilimitada** (activable): Tu habilidad especial sigue cargada
- **Volver a donde caíste** (activable): Si mueres fuera de una misión, vuelves a ese lugar en cuanto te levantas
- **Cuerpo a cuerpo explosivo** (activable): Los puñetazos y patadas explotan al golpear
- **Opacidad** (selección): Lo transparente que eres
- **Congelarte** (activable): No puedes moverte de donde estás
- **Restaurar todas las constantes** (acción): Todas las constantes del juego (salud, blindaje y demás) al máximo
- **Usar habilidad especial** (acción): Activa tu habilidad especial ahora
- **Rellenar concentración** (acción): Llena ahora el medidor de concentración (cámara lenta al apuntar)

### Dinero

- **Añadir dinero** (selección): Elige una cantidad y pulsa Seleccionar para añadirla a la cartera
- **Añadir dinero al banco** (selección): Pick an amount, then Select a add it a the bank account
- **Fijar efectivo** (acción): Escribe una cantidad: tu efectivo pasa a ser exactamente esa (20.000 $ como máximo)
- **Fijar dinero del banco** (acción): Escribe una cantidad: tu cuenta sube hasta ella con un ingreso. No puede bajar: el juego solo saca dinero cuando lo gastas
- **Bloquear el efectivo** (activable): El efectivo de tu cartera se queda como está: lo que gastas vuelve
- **Bloquear dinero del banco** (activable): Tu saldo del banco se mantiene: lo gastado se devuelve como un ingreso

### Cuerpo y ropa

- **Físico** (selección): El físico de tu personaje, sin ir al gimnasio; se guarda con tus ajustes (El del juego: ViceX deja de cambiarlo)
- **Ropa al azar** (acción): Un conjunto del juego al azar para el personaje que llevas
- **Ropa de Jason** (selección): Pone uno de los conjuntos de Jason; Seleccionar lo aplica
- **Ropa de Lucia** (selección): Pone uno de los conjuntos de Lucia; Seleccionar lo aplica
- **Otra ropa** (selección): Conjuntos para cualquiera; Seleccionar lo aplica (no todos le valen a tu personaje)
- **Jugar como** (selección): Te conviertes en otra persona; tu personaje espera, oculto e ileso (vuelve antes de guardar). Seleccionar lo hace
- **Jugar como, por nombre** (acción): Escribe el nombre del modelo de una persona, o su clave 0x..., para jugar como ella
- **Volver a tu personaje** (acción): Vuelves a ser tú, donde estás ahora
- **Cambiar de personaje** (acción): Juegas con el otro personaje de la historia, que viene a ti; si guardas, te quedas con él, así que vuelve a cambiar antes

#### Armario

- **Tipo de ropa** (selección): Qué tipo de prenda muestra Prendas, del propio catálogo de ropa del juego
- **Prendas** (selección): Cada prenda de ese tipo que le vale a tu personaje, con su nombre del juego; Seleccionar se la pone
- **Llevas puesto** (selección): Las prendas del catálogo que llevas puestas; Seleccionar se la quita
- **A quién vestir** (selección): A quién afecta esta página: a ti o a la persona elegida en Mundo > Una persona
- **Hueco de conjunto** (selección): Los diez huecos para guardar un conjunto: las opciones de abajo usan el elegido
- **Ponerse el conjunto guardado** (acción): Pone, prenda a prenda, el conjunto guardado en el hueco elegido arriba
- **Guardar este conjunto** (acción): Guarda todas las prendas del catálogo que se llevan ahora en el hueco elegido arriba
- **Borrar este conjunto** (acción): Olvida el conjunto guardado en el hueco elegido arriba
- **Ponerse su ropa** (acción): Te pones lo que lleva la persona elegida (o a la que apuntas), si le queda a tu cuerpo
- **Poner nombre al conjunto** (acción): Pone un nombre tuyo al conjunto guardado en el sitio elegido arriba; vacío lo quita

### Animaciones

- **Quién la hace** (selección): Tú, la persona elegida (o a la que apuntas), o todos los que van a pie cerca de ti
- **Sentado** (selección): Tu personaje se sienta así, donde está; Seleccionar empieza
- **De pie** (selección): Lo que hace tu personaje de pie; Seleccionar empieza
- **Apoyado** (selección): Tu personaje se apoya así; Seleccionar empieza
- **De rodillas** (selección): Lo que hace tu personaje de rodillas; Seleccionar empieza
- **Animación al azar** (acción): Una de las de arriba, la que toque
- **Repetir la última** (acción): Vuelve a empezar la última animación
- **Animación por nombre** (acción): Escribe el nombre de un escenario del juego (por ejemplo, STAND_SMOKE)
- **Parar la animación** (acción): Vuelves a controlar a tu personaje (caminar también la para)

### Artículos

- **Tipo de artículo** (selección): Qué artículos tiene la lista de abajo, del catálogo del propio juego
- **Artículo** (selección): Todos los artículos de ese tipo, por su nombre en el juego; Seleccionar te da uno

### Entrenamiento

- **Fuerza de Jason** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Cardio de Jason** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Concentración de Jason** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Fuerza de Lucia** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Cardio de Lucia** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Concentración de Lucia** (selección): Seleccionar lo pone en la historia, como los entrenamientos del juego; el cuerpo cambia al guardar y cargar
- **Leer los niveles** (acción): Marca, en las filas de arriba, el nivel que tiene ahora cada uno

### Perfil criminal

- **Nivel** (selección): El nivel de tu personaje, como lo muestra el perfil del juego; Seleccionar lo aplica (haz copia de tu partida antes)
- **Mantener nivel** (activable): Tu nivel se queda como está, o como lo elijas, hagas lo que hagas
- **Mostrar perfil** (activable): Tu nivel y tus estadísticas de delitos en pantalla, leídos del juego
- **Borrar antecedentes** (acción): Todas las estadísticas de delitos a 0 (haz copia de tu partida antes)
- **Congelar antecedentes** (activable): Tus estadísticas de delitos se quedan como están, hagas lo que hagas
- **Deshacer cambios** (acción): Tu nivel y todas las estadísticas de delitos como ViceX los leyó al principio, sin congelar ninguno

## Vehículos

- **Reparar** (acción): Arregla la carrocería y el motor de tu vehículo
- **Enderezar** (acción): Vuelve a poner tu vehículo sobre sus ruedas
- **Lavar** (acción): Quita la suciedad de tu vehículo
- **Sin llave** (acción): Desbloquea el vehículo y apaga su inmovilizador: arranca sin clonar la llave
- **Nitro infinito** (activable): El vehículo mantiene el nitro lleno (coches con nitro)

### Generar vehículo

- **Generar con rendimiento máximo** (activable): Los vehículos nuevos vienen con las mejores mejoras
- **Generar dentro** (activable): Te pone al volante de cada vehículo que generes (desactivado: se queda delante de ti)
- **Vehículo al azar** (acción): Cualquier modelo de las listas de abajo
- **Generar por nombre** (acción): Escribe el nombre de modelo de un vehículo (como en vehicles.txt), o su clave como 0x..., para generarlo
- **Máximo de vehículos creados** (selección): Si hay más, se quitan los que creaste primero (nunca en el que vas)
- **Quitar el anterior** (activable): Al generar uno nuevo desaparece el anterior (salvo si vas dentro)
- **Borrar todos los generados** (acción): Desaparece cada vehículo que ViceX generó en esta sesión (no el tuyo)

### Vehículos guardados

- **Plaza del garaje** (selección): Las diez plazas para guardar un vehículo: las opciones de abajo usan la elegida
- **Crear el vehículo guardado** (acción): El vehículo guardado en la plaza elegida arriba, con sus piezas y colores
- **Guardar este vehículo** (acción): Guarda el modelo y las piezas del vehículo en el que vas, en la plaza elegida arriba
- **Vaciar esta plaza** (acción): Olvida el vehículo guardado en la plaza elegida arriba
- **Poner nombre al vehículo** (acción): Pone un nombre tuyo al vehículo guardado en el sitio elegido arriba; vacío lo quita

### Personalizar

- **Pintura** (selección): Izquierda y derecha repintan tu vehículo al instante
- **Luces de neón** (selección): Izquierda y derecha cambian el neón al instante
- **Matrícula** (selección): Izquierda y derecha cambian el texto de la matrícula al instante
- **Pintura arcoíris** (activable): Tu vehículo pasa por todos los colores
- **Sirena de policía** (selección): Una sirena de policía, luces y sonido, en tu vehículo: la activa el claxon
- **Siempre limpio** (activable): El vehículo en el que estás se mantiene limpio
- **Ensuciarlo** (acción): Cubre de suciedad el vehículo en el que estás
- **Luces** (selección): Las luces de tu vehículo; Seleccionar lo aplica
- **Puertas** (selección): Abre o cierra las puertas; Seleccionar lo aplica
- **Intermitentes** (selección): Los intermitentes de tu vehículo; Seleccionar lo aplica
- **Librea** (selección): El diseño de pintura del vehículo en el que vas, si tiene; Seleccionar lo aplica
- **Extras** (selección): Los extras del vehículo en el que vas (techo, barras, alerón...); Seleccionar cambia uno, o todos

### Rendimiento

- **Modo drift** (activable): Los neumáticos pierden agarre y el coche derrapa en las curvas
- **Claxon turbo** (activable): Mantén el claxon para acelerar
- **Rendimiento máximo** (acción): Instala el mejor motor, frenos, caja de cambios y turbo
- **Impulso** (acción): Un empujón rápido hacia delante
- **Rellenar nitro** (acción): Llena el nitro del vehículo en el que vas (coches con nitro)
- **Potencia del motor** (selección): Cuánto más potente es el motor de cada vehículo que conduces
- **Velocidad máxima extra** (selección): Cuánto más rápido puede ir cada vehículo que conduces
- **Agarre** (selección): Pega el vehículo que conduces a la carretera, más cuanto más rápido va (no barcos ni aeronaves)
- **Salto del vehículo** (selección): El vehículo que conduces salta esta altura sin perder velocidad; Seleccionar salta
- **Reparación automática** (activable): El motor, la carrocería y el depósito se mantienen enteros
- **Potencia de frenado** (selección): Con cuánta fuerza frena el vehículo que conduces mientras pisas el freno
- **Cronómetro de aceleración** (activable): En pantalla: 0-100, 0-200, 400 m, velocidad máxima y frenada desde 100, en cada salida parado
- **Medidor de saltos** (activable): El tiempo en el aire, la longitud y la altura de cada salto, al aterrizar

### Seguridad y ayudas

- **Vehículo invencible** (activable): Tu vehículo no recibe daño
- **Neumáticos antibalas** (activable): Tus neumáticos no pueden reventar
- **Cinturón** (activable): No sales por el parabrisas al chocar
- **No caer de la moto** (activable): No te caes de la moto al chocar
- **Arreglar neumáticos** (acción): Repara todos los neumáticos del vehículo en el que vas
- **Piloto automático al punto de ruta** (acción): El vehículo en el que estás va solo al punto de ruta del mapa
- **Parar piloto automático** (acción): Vuelves a tomar el volante
- **Pasear en coche** (acción): El vehículo en el que vas conduce solo por la ciudad, sin fin; Parar piloto automático lo termina
- **Velocidad del piloto automático** (selección): Lo rápido que conducen el piloto automático y el paseo
- **Estilo de conducción** (selección): Cómo conducen el piloto automático y el paseo
- **Sin daño al vehículo** (activable): Tu vehículo no se abolla, sus luces no se rompen y no se incendia
- **Vehículo sin gravedad** (activable): Tu vehículo no cae
- **Control de crucero** (activable): Suelta el acelerador y el vehículo mantiene esa velocidad hasta que frenes
- **Limitador de velocidad** (selección): El vehículo que conduces nunca pasa de esta velocidad

### Propiedad

- **Borrar vehículo** (acción): Borra el vehículo en el que estás
- **Hacerlo mío** (acción): El vehículo en el que estás pasa a ser tu coche, guardado en la partida; tu coche actual va a una plaza libre del garaje, así que hace falta una (haz copia de tu partida antes)
- **Quitar rastreador** (acción): Quita todos los rastreadores del vehículo en el que vas, también los avanzados, y te dice si llevaba alguno
- **Puertas de tu último vehículo** (selección): Bloquea o desbloquea tu vehículo desde donde estés; Seleccionar lo aplica
- **Traer el último vehículo** (acción): Tu último vehículo, delante de ti
- **Borrar el último generado** (acción): Quita el último vehículo que generaste, esté donde esté
- **Explotar el último vehículo** (acción): Hace explotar tu último vehículo (contigo dentro, si estás)

### Combustible y motor

- **Repostar** (acción): Llena todos los depósitos del vehículo
- **Frenar en seco** (acción): Tu vehículo se detiene al instante
- **Combustible infinito** (activable): El vehículo nunca se queda sin combustible
- **Motor siempre encendido** (activable): El motor sigue encendido cuando bajas
- **Motor** (selección): Arranca o apaga el motor; Seleccionar lo aplica

### Piezas del vehículo

- **Tipo de pieza** (selección): Los huecos para piezas del vehículo en el que vas; Seleccionar los lee
- **Pieza** (selección): Todas las piezas que encajan ahí, por su nombre en el juego; Seleccionar la monta
- **Quitar la pieza** (acción): Se quita la pieza montada en ese hueco

### Radio

- **Siguiente canción** (acción): Salta a la siguiente canción de la radio que escuchas
- **Apagar la radio** (acción): Apaga tu radio
- **Encender la radio** (acción): Vuelve a encender tu radio

## Armas

- **Dar todas las armas** (acción): Llena cada hueco libre de tu cuerpo (2 armas largas, 2 cortas, una cuerpo a cuerpo, una arrojadiza) con mucha munición
- **Arma por nombre** (selección): Todas las armas del juego, por su nombre; Seleccionar te da una, si tienes hueco
- **Hueco de equipamiento** (selección): Los cinco huecos para guardar tus armas: las dos opciones de abajo usan el elegido
- **Dar el equipamiento** (acción): Las armas guardadas en el hueco elegido arriba, con sus piezas, en lugar de las que llevas
- **Guardar el equipamiento** (acción): Guarda las armas que llevas, con sus piezas, en el hueco elegido arriba
- **Poner nombre al equipamiento** (acción): Pone un nombre tuyo a las armas guardadas en el sitio elegido arriba; vacío lo quita
- **Soltar el arma actual** (acción): Suelta el arma que tienes en las manos
- **Quitar todas las armas** (acción): Quita todas las armas que llevas

### Munición

- **Munición infinita** (activable): Tu cargador nunca se vacía, así que nunca recargas
- **Sin recarga** (activable): Tu cargador nunca se vacía, así que nunca recargas
- **Munición explosiva** (activable): Las balas explotan donde impactan
- **Tipo de explosión** (selección): La explosión de la munición explosiva
- **Munición incendiaria** (activable): Las balas prenden fuego a lo que tocan
- **Tipo de fuego** (selección): El fuego de la munición incendiaria
- **Sin dispersión** (activable): Las balas van donde apuntas y el círculo no crece al disparar
- **Sin retroceso** (activable): Tu arma no sube al disparar
- **Munición llena** (acción): Toda la munición de cada tipo que puedas llevar
- **Recargar el arma actual** (acción): Llena el arma que tienes en las manos
- **Quitar toda la munición** (acción): Cada arma que llevas: cargador vacío y sin balas (Recargar las devuelve)

### Daño

- **Matar de un golpe** (activable): Tus armas y puños hacen mucho más daño
- **Pistola de teletransporte** (activable): Dispara a un sitio para ir allí
- **Multiplicador de daño** (selección): Cuánto más daño haces (Matar de un golpe va más allá)

### Puntería

- **Ayuda de puntería** (activable): Tu disparo también alcanza a la persona más cercana a la mira, dentro de un círculo (solo gente del modo historia)
- **Ayuda de puntería: dónde** (selección): Dónde da el disparo asistido
- **Ayuda de puntería: círculo** (selección): A qué distancia de la mira puede estar alguien, en grados
- **Dispersión de las balas** (selección): Cuánto se desvían tus balas respecto a lo propio del arma (Sin dispersión, si está activada, manda)
- **Apertura de la mira** (selección): Lo máximo que se abre la mira al disparar, respecto a lo propio del arma
- **Apertura por disparo** (selección): Cuánto abre la mira cada disparo, respecto a lo propio del arma
- **Recuperación de la mira** (selección): Lo rápido que se vuelve a cerrar la mira, respecto a lo propio del arma

## Mundo

- **Hora** (selección): Izquierda y derecha cambian la hora al instante
- **Clima** (selección): Izquierda y derecha cambian el clima al instante
- **Congelar la hora** (activable): Detiene el reloj en la hora actual
- **Generar animal** (selección): Elige un animal y pulsa Seleccionar para generarlo cerca

### Clima y cielo

- **Apagón** (activable): Apaga las luces a lo lejos
- **Ambiente** (selección): Clima y hora para crear ambiente. Selecciona para aplicar
- **Lluvia** (selección): Lo fuerte que llueve; Seleccionar lo aplica
- **Nieve** (selección): Copos blancos (el granizo del juego) con cielo lluvioso, y el nivel de nieve del suelo; Desactivado devuelve el tiempo. Seleccionar lo aplica
- **Viento** (selección): Lo fuerte que sopla el viento; Seleccionar lo aplica
- **Rayo** (acción): Un rayo, ahora
- **Olas** (selección): Lo agitado que está el mar; Seleccionar lo aplica

### Tiempo y física

- **Velocidad del juego** (selección): Cámara lenta para todo el juego
- **Lento con el menú abierto** (activable): El juego va diez veces más lento mientras usas el menú
- **Gravedad** (selección): Menos gravedad para ti y todo lo que te rodea
- **Momento del día** (selección): Ajusta el reloj; Seleccionar lo aplica
- **Velocidad del reloj** (selección): Lo rápido que avanza el reloj del juego
- **Nivel del mar** (selección): Inunda la ciudad o vacía el mar; Seleccionar lo aplica

### Tráfico y población

- **Sin tráfico** (activable): Mantiene los coches fuera de las calles cercanas
- **Sin peatones** (activable): Mantiene a la gente fuera de las calles cercanas
- **Ciudad fantasma** (activable): Sin tráfico ni gente, y la zona se despeja cada pocos segundos
- **Densidad de tráfico** (selección): Cuántos coches circulan
- **Densidad de peatones** (selección): Cuánta gente camina
- **Sin trenes** (activable): No circulan trenes
- **Sin barcos** (activable): No navegan barcos
- **Modo disturbios** (activable): La gente de la calle se pelea entre sí, algunos armados
- **Los disturbios te incluyen** (activable): Con el modo disturbios, todos van también contra ti
- **Mantener la zona despejada** (activable): La gente y los coches a tu alrededor se quitan cada pocos segundos (no tú ni los tuyos)
- **Despejar zona** (acción): Elimina una vez a la gente y los coches cercanos (no a ti ni a los tuyos, ni los de una misión)
- **Apagar incendios** (acción): Se apagan todos los fuegos a menos de 150 m

### Policía

- **Borrar recompensa y búsqueda** (acción): Desaparecen tus estrellas, tu recompensa y el interés de la policía

#### Búsqueda

- **Nivel de búsqueda máximo** (selección): Las estrellas máximas que te puede dar la policía; Seleccionar lo aplica
- **Congelar nivel de búsqueda** (activable): Tus estrellas se quedan como están
- **Borrar nivel de búsqueda** (acción): Tus estrellas desaparecen, una vez
- **Borrar la búsqueda** (acción): Las estrellas rojas que la policía mantiene tras las de búsqueda: «búsqueda terminada» al momento
- **Borrar la identificación** (acción): Los iconos bajo la búsqueda: la policía olvida lo que te vio llevar y conducir
- **Búsqueda de seis estrellas** (acción): Seis estrellas, más allá de las cinco normales
- **Nunca arrestado** (activable): Un arresto se deshace en cuanto empieza
- **Dificultad de búsqueda** (selección): Lo duro que te persigue la policía; Seleccionar lo aplica

#### Comportamiento

- **La policía te ignora** (activable): La policía no reacciona a lo que haces
- **Sin testigos** (activable): La gente a tu alrededor no denuncia tus delitos
- **Sin policía aleatoria** (activable): No aparecen patrullas a tu alrededor
- **Sin envío de policía** (activable): No mandan policía a por ti cuando te buscan
- **Actitud de la policía** (selección): Lo que siente la policía por ti; Seleccionar lo aplica
- **Actitud de las bandas** (selección): Lo que sienten los criminales por ti; Seleccionar lo aplica
- **Actitud del ejército** (selección): Lo que siente el ejército por ti; Seleccionar lo aplica

### NPC

- **Generar persona** (selección): Alguien delante de ti, como tú o como la persona más cercana; Seleccionar lo crea
- **Alcance cercano** (selección): Hasta dónde llegan las opciones de abajo
- **Crear persona por nombre** (acción): Escribe el nombre del modelo de una persona, o su clave 0x...: aparece delante de ti

#### Personas

- **Todos te ignoran** (activable): Nadie reacciona: policía, bandas ni gente de la calle
- **Todos huyen** (activable): La gente de la calle huye de ti
- **Congelar a la gente cercana** (activable): La gente a tu alrededor no puede moverse
- **Gente cercana invencible** (activable): La gente a tu alrededor no puede ser herida
- **La gente cercana no puede apuntar** (activable): La gente a tu alrededor falla todos los disparos
- **Matar a la gente cercana** (acción): Todos a tu alrededor mueren (no el otro personaje; una misión puede fallar)
- **Lanzar a la gente cercana** (acción): Lanza por los aires a todos a tu alrededor
- **Desarmar a la gente cercana** (acción): Vacía las armas de todos a tu alrededor
- **Actitud de todos** (selección): Lo que siente cada grupo por ti; Seleccionar lo aplica (Neutral es lo más parecido al juego)

#### Vehículos cercanos

- **Congelar vehículos cercanos** (activable): Los vehículos a tu alrededor se paran donde están
- **Explotar vehículos cercanos** (acción): Hace explotar todos los vehículos a tu alrededor, menos el tuyo
- **Lanzar vehículos cercanos** (acción): Lanza por los aires todos los vehículos a tu alrededor
- **Puertas de vehículos cercanos** (selección): Bloquea o desbloquea todos los vehículos cercanos; Seleccionar lo aplica

#### Guardaespaldas

- **Guardaespaldas** (selección): Un guardaespaldas armado delante de ti: no se le puede herir, te sigue y lucha por ti; Seleccionar llama a uno (hasta seis)
- **Arma de los guardaespaldas** (selección): Lo que llevan los próximos guardaespaldas
- **Despedir guardaespaldas** (acción): Tus guardaespaldas se van
- **Traer a los guardaespaldas** (acción): Tus guardaespaldas, a tu lado ahora
- **Escuadrón de guardaespaldas** (acción): Tres guardaespaldas más a la vez, del tipo y arma elegidos (seis como máximo)
- **Reclutar a quien apuntas** (acción): La persona a la que apuntas pasa a ser uno de tus guardaespaldas
- **Guardaespaldas: atacar a quien apuntas** (acción): Tus guardaespaldas pelean con la persona a la que apuntas hasta derribarla
- **Guardaespaldas quietos** (activable): Tus guardaespaldas se quedan donde están y solo pelean; desactivado: vuelven a seguirte

#### Campo de fuerza

- **Campo de fuerza** (activable): Aleja a la gente y los vehículos de ti
- **Fuerza del campo** (selección): Lo fuerte que empuja el campo
- **Radio del campo** (selección): Hasta dónde llega el campo

### Caja de arena

- **Telequinesis** (activable): Apunta a una persona o un vehículo para levantarlo y llevarlo; dispara para lanzarlo
- **Pistola congelante** (activable): Lo que dispares se queda donde está, hasta que apagues esto
- **Pistola de gravedad** (activable): Lo que dispares se va flotando, hasta que apagues esto
- **Pistola noqueadora** (activable): La persona a la que apuntas al disparar queda inconsciente
- **Pistola de vehículos** (activable): Cada disparo lanza un vehículo del tráfico hacia donde apuntas
- **Superpuñetazo** (activable): Quien golpees de cerca sale volando
- **Toque de fuego** (activable): Quien toques se prende fuego
- **Rastro de fuego** (activable): Dejas un rastro de fuego detrás de ti
- **Explosiones en cadena** (activable): Un vehículo que explota hace explotar a los de al lado
- **Lluvia de meteoritos** (activable): Caen meteoritos a tu alrededor
- **Tornado** (activable): Un tornado ronda cerca de ti y se lleva gente y vehículos
- **Agujero negro** (activable): Un agujero negro delante de ti atrae gente y vehículos
- **Terremoto** (activable): El suelo tiembla, y la gente y los vehículos saltan
- **Antigravedad** (activable): La gente y los vehículos cercanos flotan, y bajan cuando apagas esto
- **Zombis** (activable): La gente de la calle va a por ti con las manos
- **Lluvia de coches** (activable): Vehículos del tráfico caen del cielo a tu alrededor
- **Onda expansiva** (acción): Lanza lejos todo y a todos a tu alrededor
- **Golpe contra el suelo** (acción): Saltas y caes con fuerza: el aterrizaje es una onda expansiva
- **Asiento eyectable** (acción): Te expulsa del vehículo, por los aires

### Una persona

- **Elegir a la persona apuntada** (acción): La opción de abajo actúa sobre la persona a la que apuntas
- **Qué hacer** (selección): Se hace a la persona elegida, o a la que apuntas; Seleccionar lo hace

### Objetos

- **Elegir el objeto apuntado** (acción): La opción de abajo actúa sobre el objeto (o vehículo) al que apuntas
- **Qué hacer con él** (selección): Se hace al objeto elegido; Seleccionar lo hace
- **Crear un objeto** (selección): Objetos cotidianos del juego; Seleccionar pone uno delante de ti y lo elige
- **Objetos cerca de ti** (selección): Los que hay a menos de 30 m, primero los más cercanos; Seleccionar elige uno
- **Listar los objetos otra vez** (acción): Vuelve a leer los objetos de tu alrededor para la lista de arriba
- **Crear objeto por nombre** (acción): Escribe el nombre del modelo de un objeto, o su clave 0x...: aparece delante de ti, ya elegido
- **Paso** (selección): Cuánto mueven el objeto cada vez Subir, Bajar, Alejar, Acercar, Izquierda y Derecha
- **Paso de giro** (selección): Cuánto lo giran cada vez Girar a la izquierda y a la derecha

### Escenas

- **Hueco de la escena** (selección): Los diez huecos para guardar una escena: las opciones de abajo usan el elegido
- **Guardar la escena** (acción): Guarda todos los objetos que pusiste con ViceX, donde están ahora
- **Volver a poner la escena** (acción): Vuelve a crear sus objetos, cada uno en su sitio: ponte cerca o usa antes Ir a la escena
- **Ir a la escena** (acción): Te lleva a donde estabas cuando la guardaste
- **Poner nombre a la escena** (acción): Escribe un nombre para el hueco elegido
- **Eliminar los objetos que pusiste** (acción): Desaparecen todos los objetos que ViceX creó desde que abriste el juego; las escenas guardadas se quedan

### Retos

- **Modo caos** (activable): Una sorpresa cada cierto tiempo, con cuenta atrás en pantalla. No se guarda
- **Cada cuánto** (selección): El tiempo entre dos sorpresas
- **Intensidad** (selección): Qué sorpresas pueden salir: todas, o solo las que no pueden hacerte daño
- **Una sorpresa ahora** (acción): Una de las sorpresas del modo caos al momento, esté activado o no
- **Sobrevive a la policía** (acción): Cinco estrellas y un reloj hasta que las pierdas o mueras. Pulsa otra vez para parar
- **Tus récords** (acción): Tus mejores tiempos y saltos, diez segundos en pantalla
- **Borrar tus récords** (acción): Borra todos los récords; pulsa dos veces en 3 s

## Teletransporte

- **Al punto de ruta** (acción): Viaja al punto de ruta del mapa
- **Lugares** (selección): Elige un lugar y pulsa Seleccionar para ir allí
- **Adelante** (acción): Salta unos metros hacia delante
- **Último vehículo** (acción): Te devuelve al último vehículo que usaste

### Sitios

- **Sitios de** (selección): Qué sitios tiene la lista de abajo; Seleccionar los lista otra vez
- **Sitio** (selección): Seleccionar te lleva allí

### Guardados y personalizados

- **Guardar ubicación** (selección): Elige una ranura y pulsa Seleccionar para guardar dónde estás
- **Ir a la ubicación** (selección): Elige una ranura y pulsa Seleccionar para ir allí
- **Poner nombre a la ubicación** (selección): Elige una ranura y pulsa Seleccionar para ponerle nombre; vacío lo quita
- **A coordenadas** (acción): Escribe x y z (como las muestra Coordenadas) y ve allí
- **Al otro personaje** (acción): Te lleva al otro personaje de la historia
- **Deshacer el último teletransporte** (acción): Vuelve a donde estabas antes del último teletransporte
- **Al vehículo más cercano** (acción): Te pone al volante del vehículo más cercano

## Compañero

- **Llamar compañero** (selección): Elige un aspecto y pulsa Seleccionar. Te sigue y lucha contigo
- **Compañero invencible** (activable): Tu compañero no puede ser herido
- **Despedir compañero** (acción): Despide a tu compañero
- **Traer al otro personaje** (acción): El otro personaje de la historia, a tu lado
- **Otro personaje invencible** (activable): El otro personaje no puede ser herido
- **Relación** (selección): La relación entre Jason y Lucia; Seleccionar la aplica (haz copia de tu partida antes)
- **Mantener relación** (activable): La relación se queda en el nivel elegido arriba, haga lo que haga la historia

## Misiones

- **Saltar fase** (acción): Salta la fase de la misión en la que estás, como lo hace el propio juego
- **Saltar misión** (acción): Salta todas las fases que quedan, una cada pocos segundos, hasta que termina la misión
- **Reiniciar fase** (acción): Vuelve a empezar la fase en la que estás desde su punto de control
- **Reiniciar misión** (acción): Vuelve a empezar la misión en la que estás
- **Abandonar misión** (acción): Abandona la misión en la que estás
- **Fallar la misión** (acción): Hace fallar la misión en curso como lo hace el juego: mueres. Pulsa dos veces

## Herramientas

- **Info del juego** (acción): La versión de ViceX y lo que encontró en el juego
- **Exportar ajustes** (acción): Copia tus ajustes en vicex\settings-export.ini
- **Registrar tu estado** (acción): Escribe las referencias de tu personaje y vehículos en vicex.log
- **Guardar las estadísticas del juego** (acción): Escribe todas las estadísticas del juego en un archivo de la carpeta vicex
- **Consola de comandos** (acción): Ejecuta un comando de actions.txt; los resultados van a vicex.log
- **Coste en FPS** (acción): Lo que cuesta ViceX ahora mismo en fotogramas por segundo, y qué opciones cuestan más
- **Último cierre inesperado** (acción): Lo que se sabe de la última vez que el juego se cerró solo
- **Copiar informe del cierre** (acción): Pone el informe del último cierre en el portapapeles, para pegarlo donde pidas ayuda

### Copias de la partida

- **Copias automáticas** (selección): Tus partidas se copian al empezar el juego y antes de una opción que las cambia
- **Copiar mis partidas ahora** (acción): Una copia de tus partidas de ahora, que ViceX nunca borra
- **Copias hechas** (acción): Cuántas copias hay y cuándo se hizo la última
- **Cómo volver atrás** (acción): Una copia se recupera con el juego cerrado

### Reglas

- **Usar mis reglas** (activable): Desactivado: ninguna regla hace nada y todas se quedan como las creaste
- **Regla** (selección): Los ocho huecos para reglas: las filas de abajo son la elegida
- **Cuando** (selección): Lo que tiene que pasar para que la regla actúe
- **Haz esto** (selección): Uno de tus favoritos: pulsa F en cualquier opción para tenerla aquí
- **Ponerlo en** (selección): En qué se pone la opción cuando empieza la regla
- **Cuando termina** (selección): Si la opción vuelve a como estaba cuando deja de pasar
- **Borrar esta regla** (acción): Vacía el hueco elegido arriba
- **Copiar mis reglas como texto** (acción): Todas tus reglas como complemento, para pegarlas donde las compartas

### Complementos

- **Leer la carpeta otra vez** (acción): Busca otra vez complementos en mods\vicex\addons
- **Crear uno con lo que está activado** (acción): Guarda todas las opciones activadas, con su valor, con el nombre que pongas
- **Añadir desde el portapapeles** (acción): Copia antes el texto de un complemento: se guarda con los demás y lo usas cuando quieras
- **Copiar uno como texto** (selección): Al seleccionarlo se copia al portapapeles, para pegarlo donde lo compartas
- **Deshacer el último** (acción): Devuelve a como estaban las opciones que cambió el último complemento
- **Recording** (acción): Black bars, no HUD and nobody after you, for videos (ViceX)
- **Safety net** (acción): Two rules: heals you when your health is low, and puts your vehicle back on its wheels (ViceX)
- **Storm night** (acción): Midnight with thunder, empty streets and the clock stopped (ViceX)
- **Sunset drive** (acción): Evening light, little traffic, no police and a car that takes no damage (ViceX)

### Fotos

- **Hacer fotos** (selección): Se ven junto al menú en la opción en la que estás. ViceX se oculta un momento al hacer una
- **Foto del último vehículo** (acción): Del último que generaste, tal como se ve ahora en pantalla: gira antes la cámara
- **Dónde están** (acción): Las fotos se quedan en tu PC y ViceX no las envía a ningún sitio

## Pantalla

- **Velocímetro** (activable): Muestra tu velocidad al conducir
- **Unidades de velocidad** (selección): km/h o mph para el velocímetro
- **Coordenadas** (activable): Muestra tu posición en el mundo
- **Contador de FPS** (activable): Muestra los fotogramas por segundo
- **Ocultar el HUD** (activable): Oculta el radar y el HUD del juego
- **Línea de ayuda** (activable): Muestra esta línea bajo el menú
- **Avisos** (activable): Una línea abajo cuando una tecla puede ayudarte: vehículo volcado, poca salud o la policía detrás
- **Marcador del punto de destino** (activable): El punto de destino del mapa en pantalla, con su distancia
- **Apagar todo lo visual** (acción): Apaga todo lo que ViceX dibuja sobre el juego: ESP, mira, monitores, velocímetro, coordenadas, FPS, marcador del destino

### Cámara y HUD

- **Visión nocturna** (activable): La visión nocturna del juego
- **Visión térmica** (activable): La visión térmica del juego
- **Revelar el mapa** (activable): Quita la niebla del mapa y del minimapa mientras está activado; lo que descubriste queda igual
- **Zoom del minimapa** (selección): Cuánta ciudad muestra el minimapa
- **Pantalla limpia** (activable): Para grabar: con el menú cerrado ViceX no dibuja nada, ni avisos (solo quedan las barras de cine). No se guarda

#### Cámara

- **Primera persona** (activable): La vista en primera persona del propio juego, a pie
- **Primera persona en vehículos** (activable): Con Primera persona activada: también en vehículos
- **Barras de cine** (activable): Barras negras arriba y abajo de la pantalla
- **Sin temblor de cámara** (activable): La cámara no tiembla
- **Efecto borracho** (activable): Caminas y ves como si estuvieras borracho
- **Intensidad de los filtros** (selección): Lo fuertes que son los filtros de pantalla del juego
- **Quitar efectos de pantalla** (acción): Termina los efectos de pantalla actuales

#### Sitios de cámara

- **Cámara libre** (activable): La cámara deja a tu personaje: muévela como en el modo vuelo. Tu personaje espera donde está
- **Velocidad de la cámara libre** (selección): Lo rápido que se mueve la cámara libre (más con Esprintar pulsado)
- **Ir a donde está la cámara** (acción): Con la cámara libre activada: tu personaje aparece ahí, en el suelo
- **Hueco de cámara** (selección): Los cinco huecos para guardar el sitio de la cámara libre: las dos opciones de abajo usan el elegido
- **Llevar la cámara al sitio guardado** (acción): Con la cámara libre activada: va al hueco elegido arriba
- **Guardar el sitio de la cámara** (acción): Con la cámara libre activada: guarda dónde está en el hueco elegido arriba

#### Punto de mira y monitores

- **Mira** (selección): Una mira de ViceX en el centro de la pantalla
- **Color de la mira** (selección): El color de la mira
- **Tamaño de la mira** (selección): El tamaño de la mira
- **Monitor del jugador** (activable): Tu salud, constantes, estrellas, posición y velocidad en pantalla
- **Monitor de rendimiento** (activable): Fotogramas por segundo y memoria del juego en pantalla

### ESP

- **Solo hostiles** (activable): Personas: solo las que pelean contigo
- **Ocultar a los muertos** (activable): Sin recuadro alrededor de los muertos
- **Máximo mostrado** (selección): Cuántos dibuja el ESP como máximo, los más cercanos primero (menos cuesta menos)
- **Personas** (activable): Una caja alrededor de cada persona cercana: blanca, azul la policía, roja si pelea contigo, verde el otro personaje
- **Vehículos** (activable): Una caja amarilla alrededor de cada vehículo cercano
- **Barras de salud** (activable): La salud de cada uno junto a su caja
- **Nombres y distancia** (activable): Qué es cada uno y a qué distancia
- **Líneas** (activable): Una línea desde abajo de la pantalla hasta cada uno
- **Alcance** (selección): Hasta dónde mira el ESP
- **Estilo de caja** (selección): Cómo se ven las cajas
- **Flechas a los hostiles** (activable): Una flecha alrededor de la mira hacia cada persona que te ataca fuera de la pantalla

## Ajustes

- **Idioma** (selección): El idioma del menú
- **Tecla para abrir** (selección): Tecla que abre ViceX
- **Abrir con el mando** (selección): Botones del mando que abren ViceX. En PlayStation: R1 + derecha, L1 + R1 o L3 + R3 (los dos sticks pulsados). Desactivado deja el mando al juego
- **Estilo del menú** (selección): Barra lateral muestra las secciones junto a sus opciones. Aurora y Obsidiana son una lista, Holograma es cristal
- **Tamaño del menú** (selección): Lo grande que se ve el menú. Mediano va bien en casi todas las pantallas
- **Posición del menú** (selección): Borde izquierdo o derecho de la pantalla
- **Colores de acento** (selección): Reactivos sigue la sección en la que estás. Fijos usa un solo color
- **Color fijo** (selección): El color usado cuando los colores de acento son fijos
- **Colores de persecución con búsqueda** (activable): El menú parpadea en rojo y azul mientras la policía te persigue
- **Logo animado** (activable): Una luz recorre la X de la cabecera una vez cada vez que abres el menú
- **Reducir movimiento** (activable): Nada del menú se mueve solo: sin deslizamientos, barrido, parpadeo ni colores de policía destellando
- **Sonidos del menú** (activable): Los sonidos al moverte, elegir y volver en el menú. El sonido del juego se queda como está
- **Pantalla de bienvenida** (selección): La bienvenida al empezar el juego: una vez con cada versión nueva, siempre o nunca
- **Atajos de favoritos** (selección): Ejecuta tus nueve primeros favoritos sin el menú, en el orden de la lista
- **Teclas directas** (selección): Las teclas que diste a opciones: K sobre una opción le da una. Seleccionar quita la que se ve
- **Restablecer** (acción): Desactiva todas las opciones. Ubicaciones, perfiles y favoritos se quedan
- **Entra en nuestro Discord** (acción): Copia el enlace de invitación: ayuda, novedades y versiones nuevas
- **Estrella en GitHub** (acción): Copia el enlace. Una estrella ayuda a dar a conocer ViceX
- **Acerca de ViceX** (acción): Muestra la versión que usas y los créditos

### Teclas

- **Tecla de la rueda rápida** (selección): Mantenla para ver tus ocho primeros favoritos en círculo; eliges con flechas o del 1 al 8 y al soltar se usa
- **Rueda rápida con el mando** (selección): Mantén los dos botones y apunta con una palanca; al soltar se usa el elegido
- **Tecla de los avisos** (selección): Hace lo que dice el aviso en pantalla: endereza tu vehículo, te cura o te libra de la policía

### Perfiles

- **Guardar en** (selección): Elige una ranura y pulsa Seleccionar para guardar ahí todas las opciones
- **Cargar** (selección): Elige una ranura y pulsa Seleccionar para cambiar a sus opciones
- **Claro** (selección): Elige una ranura y pulsa Seleccionar para vaciarla
- **Renombrar** (selección): Elige una ranura y pulsa Seleccionar para ponerle nombre
- **Exportar** (selección): Elige una ranura y pulsa Seleccionar para escribirla en vicex\profiles\profile-1.ini (2, 3) y compartirla
- **Importar** (selección): Elige una ranura y pulsa Seleccionar para cargar en ella vicex\profiles\profile-1.ini (2, 3)

### Holograma

- **Cristal** (selección): Lo transparente que es el menú. Un cristal más claro se lee peor en escenas brillantes
- **Tono** (selección): Color de los bordes, las líneas y la cabecera
- **Brillo** (selección): Intensidad del brillo de selección
- **Líneas de escaneo** (activable): Finas líneas horizontales sobre el menú
- **Barrido de luz** (activable): Una franja de luz que pasa por el menú
- **Separación de color** (activable): Un ligero desfase de color en el texto resaltado
- **Parpadeo al aparecer** (activable): El menú parpadea al abrirse
- **Marcas de esquina** (activable): Marcas en las esquinas del menú
- **Restaurar holograma por defecto** (acción): Vuelve al aspecto por defecto

