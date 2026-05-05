-- ============================================================================
-- 📘 LECCIÓN 02: Filtrando Datos con WHERE
-- ============================================================================
--
-- En la lección anterior aprendimos a ver datos. Pero ver TODOS los datos
-- no siempre es útil. Lo interesante es poder FILTRAR: buscar solo lo que
-- nos interesa.
--
-- Para eso existe WHERE (en español: "DONDE").
--
-- WHERE funciona como un filtro: de todas las filas, solo muestra las que
-- cumplen una condición.
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  ANATOMÍA DE WHERE                                         │
-- │                                                             │
-- │  SELECT columnas                                            │
-- │  FROM tabla                                                 │
-- │  WHERE condición;                                           │
-- │                                                             │
-- │  La condición es una comparación que puede ser:             │
-- │    =     igual a                                            │
-- │    !=    diferente de (también se escribe <>)                │
-- │    >     mayor que                                          │
-- │    <     menor que                                          │
-- │    >=    mayor o igual que                                  │
-- │    <=    menor o igual que                                  │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: Accidentes en un estado específico
-- ---------------------------------------------------------------------------
-- "Muéstrame los accidentes que ocurrieron en Texas"
--
-- Cuando el valor es TEXTO, va entre comillas simples: 'Texas'
-- Los números NO llevan comillas.

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
LIMIT 10;


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: Accidentes con más de una muerte
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes donde murieron más de 3 personas"
--
-- Aquí usamos > (mayor que) con un número.

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Causa_del_Accidente
FROM accidentes
WHERE Muertes > 3
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: Accidentes en la lluvia
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que ocurrieron con lluvia"

SELECT Nombre_de_Estado, Nombre_Ciudad, Clima, Luz, Causa_del_Accidente
FROM accidentes
WHERE Clima = 'Rain'
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Accidentes nocturnos
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que ocurrieron después de las 10pm (hora 22)"
--
-- Como la hora está en formato 24 horas (0-23), las 10pm = hora 22.

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Minuto, Luz, Muertes
FROM accidentes
WHERE Hora >= 22
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: Accidentes NO en intersecciones
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que NO ocurrieron en una intersección"
--
-- Usamos != (diferente de) o también puedes usar <>

SELECT Nombre_de_Estado, Calle, Tipo_Interseccion, Causa_del_Accidente
FROM accidentes
WHERE Tipo_Interseccion != 'Not an Intersection'
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: Accidentes en zonas rurales
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes en zonas rurales"

SELECT Nombre_de_Estado, Nombre_Ciudad, Rural_o_Urbano, Nombre_Ruta, Muertes
FROM accidentes
WHERE Rural_o_Urbano = 'Rural'
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: ¿Cuántos accidentes hubo en California?
-- ---------------------------------------------------------------------------
-- Podemos combinar WHERE con COUNT(*) para contar solo los que nos interesan.

SELECT COUNT(*)
FROM accidentes
WHERE Nombre_de_Estado = 'California';

-- Compara con el total:
SELECT COUNT(*) FROM accidentes;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- ¿Cuántos accidentes ocurrieron en Florida?
-- (Pista: usa COUNT(*) con WHERE)



-- EJERCICIO 2:
-- Muestra los accidentes que ocurrieron en Enero (Nombre_Mes = 'January').
-- Muestra el estado, ciudad, día y muertes. Limita a 20 resultados.



-- EJERCICIO 3:
-- ¿Cuántos accidentes ocurrieron con nieve? (Clima = 'Snow')



-- EJERCICIO 4:
-- Muestra los primeros 15 accidentes donde la condición de luz era
-- "Daylight" (de día). Muestra estado, ciudad, hora y muertes.



-- EJERCICIO 5:
-- ¿Cuántos accidentes involucraron al menos 1 peatón? (Peatones >= 1)
-- (Pista: usa COUNT(*) con WHERE)



-- EJERCICIO 6:
-- Muestra los accidentes que ocurrieron exactamente a las 12:00
-- (Hora = 12 y Minuto = 0). Muestra estado, ciudad y muertes.
-- Limita a 10 resultados.
-- (Pista: puedes usar AND para combinar dos condiciones.
--  Lo veremos más en la lección 06, pero inténtalo)



-- EJERCICIO 7:
-- Muestra los accidentes donde la causa fue "Pedestrian" (peatón).
-- Muestra estado, ciudad, hora, luz y muertes. Limita a 20.
-- (Pista: Causa_del_Accidente = 'Pedestrian')



-- EJERCICIO 8 (Desafío):
-- Muestra los accidentes donde hubo exactamente 0 peatones involucrados
-- pero más de 2 vehículos automotores. Muestra estado, ciudad, peatones,
-- Vehiculos_automotores y muertes. Limita a 15.
-- (Pista: usa AND entre condiciones:
--  WHERE Peatones = 0 AND Vehiculos_automotores > 2)



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   WHERE condición   → Filtra filas que cumplen la condición
--   =                 → Igual a
--   != o <>           → Diferente de
--   > < >= <=         → Comparaciones numéricas
--   'texto'           → Los valores de texto van entre comillas simples
--   123               → Los números NO llevan comillas
--
-- Estructura:
--
--   SELECT columnas
--   FROM tabla
--   WHERE condición
--   LIMIT cantidad;
--
-- ⚠️ OJO: SQL distingue entre mayúsculas y minúsculas en los VALORES.
--   'Texas' ≠ 'texas' ≠ 'TEXAS'
--   Asegúrate de escribir el valor exacto como aparece en los datos.
--
-- ➡️ Siguiente: 03_ordenando_resultados.sql
-- ============================================================================
