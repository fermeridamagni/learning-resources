-- ============================================================================
-- 📘 LECCIÓN 04: Contando y Agrupando con GROUP BY
-- ============================================================================
--
-- Aquí es donde SQL se vuelve REALMENTE poderoso para análisis de datos.
--
-- Hasta ahora hemos visto filas individuales. Pero para analizar datos,
-- necesitamos hacer RESÚMENES: "¿cuántos accidentes por estado?",
-- "¿qué mes tuvo más muertes?", etc.
--
-- Para eso combinamos COUNT() con GROUP BY.
--
-- Piensa en GROUP BY como agrupar tus datos en "cajones" y luego
-- contar cuántos hay en cada cajón.
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  ¿CÓMO FUNCIONA GROUP BY?                                  │
-- │                                                             │
-- │  Imagina que tienes una pila de cartas con estados:         │
-- │  Texas, California, Texas, Florida, California, Texas...    │
-- │                                                             │
-- │  GROUP BY es como separar las cartas en pilas por estado:   │
-- │  📚 Texas(3)  📚 California(2)  📚 Florida(1)              │
-- │                                                             │
-- │  Y COUNT(*) cuenta cuántas cartas hay en cada pila.         │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: ¿Cuántos accidentes por estado?
-- ---------------------------------------------------------------------------
-- "Agrupa los accidentes por estado y cuenta cuántos hay en cada uno"
--
-- GROUP BY Nombre_de_Estado → Crea un grupo por cada estado diferente
-- COUNT(*)                  → Cuenta cuántos accidentes hay en cada grupo

SELECT Nombre_de_Estado, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Nombre_de_Estado
ORDER BY total_accidentes DESC
LIMIT 10;

-- 📝 NOTA: "AS total_accidentes" le da un NOMBRE a la cuenta.
--    Sin el AS, la columna se llamaría "COUNT(*)" que es feo y confuso.
--    AS se llama "alias" — es un apodo para la columna.


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: ¿Cuántos accidentes por mes?
-- ---------------------------------------------------------------------------
-- "¿En qué meses ocurren más accidentes fatales?"

SELECT Nombre_Mes, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Nombre_Mes
ORDER BY total_accidentes DESC;

-- 🤔 ¿Qué mes tiene más accidentes? ¿Te sorprende?


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: Accidentes por condición climática
-- ---------------------------------------------------------------------------
-- "¿Bajo qué clima ocurren más accidentes?"

SELECT Clima, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Clima
ORDER BY total_accidentes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Accidentes por hora del día
-- ---------------------------------------------------------------------------
-- "¿A qué hora del día ocurren más accidentes fatales?"
--
-- Este es un análisis MUY interesante para seguridad vial.

SELECT Hora, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Hora
ORDER BY Hora ASC;

-- 📊 Observa el patrón: ¿hay más accidentes de día o de noche?
--    ¿Cuál es la hora pico?


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: Accidentes por tipo de ruta
-- ---------------------------------------------------------------------------
-- "¿En qué tipo de ruta ocurren más accidentes?"

SELECT Nombre_Ruta, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Nombre_Ruta
ORDER BY total_accidentes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: Accidentes Rural vs Urbano
-- ---------------------------------------------------------------------------
-- "¿Hay más accidentes en zonas rurales o urbanas?"

SELECT Rural_o_Urbano, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Rural_o_Urbano
ORDER BY total_accidentes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: Agrupar por MÚLTIPLES columnas
-- ---------------------------------------------------------------------------
-- "¿Cuántos accidentes por estado Y por clima?"
--
-- Puedes agrupar por más de una columna. Esto crea un grupo para cada
-- combinación única.

SELECT Nombre_de_Estado, Clima, COUNT(*) AS total_accidentes
FROM accidentes
GROUP BY Nombre_de_Estado, Clima
ORDER BY Nombre_de_Estado, total_accidentes DESC
LIMIT 30;


-- ---------------------------------------------------------------------------
-- EJEMPLO 8: GROUP BY + WHERE — Filtrar ANTES de agrupar
-- ---------------------------------------------------------------------------
-- "De los accidentes en zonas urbanas, ¿cuántos hay por estado?"
--
-- WHERE filtra PRIMERO, y luego GROUP BY agrupa lo que quedó.

SELECT Nombre_de_Estado, COUNT(*) AS accidentes_urbanos
FROM accidentes
WHERE Rural_o_Urbano = 'Urban'
GROUP BY Nombre_de_Estado
ORDER BY accidentes_urbanos DESC
LIMIT 10;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- ¿Cuántos accidentes hubo por cada condición de luz?
-- (Columna: Luz)
-- Ordena de mayor a menor.



-- EJERCICIO 2:
-- ¿Cuántos accidentes hubo por cada causa de accidente?
-- (Columna: Causa_del_Accidente)
-- Muestra los 10 tipos más frecuentes.



-- EJERCICIO 3:
-- De los accidentes que ocurrieron con lluvia (Clima = 'Rain'),
-- ¿cuántos hubo por estado?
-- Muestra los 10 estados con más accidentes bajo lluvia.



-- EJERCICIO 4:
-- ¿Cuántos accidentes hay por cada tipo de intersección?
-- (Columna: Tipo_Interseccion)
-- Ordena de mayor a menor.



-- EJERCICIO 5:
-- ¿Cuántos accidentes hay por cada dueño de calle (Dueno_Calle)?
-- Ordena de mayor a menor.
-- ¿Quién es responsable de más calles con accidentes fatales?



-- EJERCICIO 6:
-- Cuenta los accidentes por mes (Mes), pero solo para el estado
-- de California. Ordena por número de mes ascendente.
-- (Pista: usa WHERE antes de GROUP BY)



-- EJERCICIO 7:
-- ¿Cuántos accidentes hay por cada combinación de Rural_o_Urbano
-- y Nombre_Ruta? Ordena por total de mayor a menor.
-- (Pista: GROUP BY Rural_o_Urbano, Nombre_Ruta)



-- EJERCICIO 8 (Desafío):
-- ¿Cuántos accidentes hay por cada combinación de Clima y Luz?
-- Por ejemplo: "Clear" + "Daylight", "Rain" + "Dark - Not Lighted", etc.
-- Ordena por total de mayor a menor. Muestra los 15 primeros.



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   GROUP BY columna      → Agrupa filas que tienen el mismo valor
--   COUNT(*)              → Cuenta cuántas filas hay en cada grupo
--   AS nombre             → Le da un alias (apodo) a una columna
--   GROUP BY col1, col2   → Agrupa por combinación de columnas
--
-- Orden de las cláusulas:
--
--   SELECT columnas
--   FROM tabla
--   WHERE condición        ← Filtra ANTES de agrupar
--   GROUP BY columnas      ← Agrupa
--   ORDER BY columna
--   LIMIT cantidad
--
-- ⚠️ REGLA IMPORTANTE:
--   Cuando usas GROUP BY, en SELECT solo puedes poner:
--   1. Las columnas por las que agrupas
--   2. Funciones de agregación (COUNT, SUM, AVG, etc.)
--
-- ➡️ Siguiente: 05_funciones_agregacion.sql
-- ============================================================================
