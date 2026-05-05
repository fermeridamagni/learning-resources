-- ============================================================================
-- 📘 LECCIÓN 01: Tu Primera Consulta
-- ============================================================================
--
-- ¡Bienvenido a SQL!
--
-- SQL es un lenguaje para hacer PREGUNTAS a una base de datos.
-- Cada pregunta se llama "consulta" (query en inglés).
--
-- Imagina que tienes una tabla gigante con datos de accidentes de tránsito.
-- SQL te permite decir: "Muéstrame los primeros 10 accidentes".
--
-- 🔧 CÓMO EJECUTAR:
--    1. Selecciona UNA consulta (desde el SELECT hasta el ;)
--    2. Cmd+Shift+P → "SQLite: Run Selected Query"
--    3. Elige la base de datos: accidentes_usa_2022.db
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  ¿QUÉ ES SELECT?                                          │
-- │                                                             │
-- │  SELECT es la palabra clave más importante de SQL.          │
-- │  Le dice a la base de datos: "Quiero ver estos datos".      │
-- │                                                             │
-- │  Piensa en SELECT como señalar con el dedo las columnas     │
-- │  que quieres ver de una tabla.                              │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: Ver TODAS las columnas de los primeros 10 accidentes
-- ---------------------------------------------------------------------------
-- SELECT *        → "Selecciona TODAS las columnas" (el * significa "todo")
-- FROM accidentes → "De la tabla accidentes"
-- LIMIT 10        → "Solo muéstrame 10 filas"
--
-- 👉 Selecciona las 3 líneas de abajo y ejecútalas:

SELECT *
FROM accidentes
LIMIT 10;


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: Ver solo ALGUNAS columnas
-- ---------------------------------------------------------------------------
-- No siempre quieres ver todas las columnas. Puedes elegir cuáles ver
-- escribiendo sus nombres separados por comas.
--
-- Esta consulta dice:
-- "Muéstrame el estado, la ciudad, la hora y las muertes
--  de los primeros 10 accidentes"

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Muertes
FROM accidentes
LIMIT 10;


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: ¿Cuántos accidentes hay en total?
-- ---------------------------------------------------------------------------
-- COUNT(*) es una función que CUENTA cuántas filas hay.
-- En lugar de mostrar los datos, te da un número.
--
-- Es como preguntar: "¿Cuántas filas tiene esta tabla?"

SELECT COUNT(*) 
FROM accidentes;

-- Resultado: 39,221 accidentes fatales en 2022. Sí, es mucho.


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Ver las condiciones del accidente
-- ---------------------------------------------------------------------------
-- Podemos elegir columnas diferentes según lo que queramos analizar.
-- Aquí vemos las condiciones: luz, clima, causa, y si fue en zona rural/urbana.

SELECT Nombre_de_Estado, Calle, Luz, Clima, Rural_o_Urbano, Causa_del_Accidente
FROM accidentes
LIMIT 15;


-- ============================================================================
-- 🧪 EJERCICIOS — ¡Ahora tú!
-- ============================================================================
-- Escribe tus consultas debajo de cada ejercicio.
-- Recuerda: selecciona tu consulta y ejecútala.

-- EJERCICIO 1:
-- Muestra las columnas Nombre_de_Estado, Nombre_Ciudad y Clima
-- de los primeros 20 accidentes.
-- (Pista: usa SELECT, FROM y LIMIT)



-- EJERCICIO 2:
-- Muestra TODAS las columnas pero solo los primeros 5 accidentes.
-- (Pista: recuerda que * significa "todas las columnas")



-- EJERCICIO 3:
-- Muestra solo la columna Causa_del_Accidente de los primeros 10 registros.
-- Observa los diferentes tipos de causas que hay.



-- EJERCICIO 4:
-- Muestra las columnas Nombre_de_Estado, Hora, Minuto y Muertes
-- de los primeros 25 accidentes.
-- Fíjate en los rangos de horas — ¿a qué hora del día ocurren?



-- EJERCICIO 5:
-- Muestra las columnas Calle, Nombre_Ruta y Rural_o_Urbano
-- de los primeros 15 accidentes.
-- Observa: ¿hay más accidentes en calles rurales o urbanas?



-- EJERCICIO 6:
-- Muestra las columnas Latitud y Longitud de los primeros 10 accidentes.
-- Estas son coordenadas geográficas — podrías buscarlas en Google Maps.



-- EJERCICIO 7:
-- Muestra las columnas Nombre_de_Estado, Nombre_Condado, Nombre_Ciudad
-- y Muertes de los primeros 12 accidentes.
-- Observa la jerarquía: Estado > Condado > Ciudad.



-- EJERCICIO 8 (Desafío):
-- Ejecuta COUNT(*) para contar el total de accidentes.
-- Ahora intenta lo mismo pero con la columna Nombre_Ciudad:
--   SELECT COUNT(Nombre_Ciudad) FROM accidentes;
-- ¿Da el mismo número? ¿Por qué podría ser diferente?
-- (Pista: COUNT(columna) no cuenta los valores NULL/vacíos)



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   SELECT columnas   → Elige qué columnas quieres ver
--   SELECT *          → Muestra todas las columnas
--   FROM tabla        → De qué tabla quieres los datos
--   LIMIT número      → Limita cuántas filas ver
--   COUNT(*)          → Cuenta cuántas filas hay
--
-- Estructura básica de una consulta:
--
--   SELECT columna1, columna2
--   FROM nombre_tabla
--   LIMIT cantidad;
--
-- ¡No olvides el punto y coma (;) al final de cada consulta!
--
-- ➡️ Siguiente: 02_filtrando_datos.sql
-- ============================================================================
