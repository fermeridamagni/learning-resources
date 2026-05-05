-- ============================================================================
-- 📘 LECCIÓN 03: Ordenando Resultados con ORDER BY
-- ============================================================================
--
-- Hasta ahora los datos salen en el orden en que están guardados.
-- Pero muchas veces quieres ver los datos ORDENADOS: de mayor a menor,
-- en orden alfabético, por fecha, etc.
--
-- Para eso existe ORDER BY (en español: "ORDENA POR").
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  CÓMO FUNCIONA ORDER BY                                    │
-- │                                                             │
-- │  SELECT columnas                                            │
-- │  FROM tabla                                                 │
-- │  ORDER BY columna ASC;    ← De menor a mayor (A→Z, 0→9)    │
-- │                                                             │
-- │  SELECT columnas                                            │
-- │  FROM tabla                                                 │
-- │  ORDER BY columna DESC;   ← De mayor a menor (Z→A, 9→0)    │
-- │                                                             │
-- │  ASC  = Ascendente  (de menor a mayor) — es el predeterminado│
-- │  DESC = Descendente (de mayor a menor)                      │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: Accidentes con más muertes primero
-- ---------------------------------------------------------------------------
-- "Muéstrame los 20 accidentes con más muertes, de mayor a menor"
--
-- DESC = descendente = de mayor a menor

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Causa_del_Accidente, Hora
FROM accidentes
ORDER BY Muertes DESC
LIMIT 20;

-- 😱 ¡Mira los resultados! ¿Cuántas muertes tuvo el accidente más grave?


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: Orden alfabético por estado
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes ordenados por estado de A a Z"
--
-- Si no pones ASC ni DESC, SQL usa ASC por defecto.

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes
FROM accidentes
ORDER BY Nombre_de_Estado
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: Accidentes más temprano del día
-- ---------------------------------------------------------------------------
-- "¿Cuáles son los accidentes que ocurrieron más temprano?"

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Minuto, Luz, Muertes
FROM accidentes
ORDER BY Hora ASC, Minuto ASC
LIMIT 20;

-- 📝 NOTA: Puedes ordenar por MÚLTIPLES columnas separadas por comas.
--    Primero ordena por Hora, y si hay empate, ordena por Minuto.


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Combinar WHERE con ORDER BY
-- ---------------------------------------------------------------------------
-- "Muéstrame los accidentes en California, ordenados por muertes"
--
-- Primero filtra (WHERE), luego ordena (ORDER BY).
-- El orden de las cláusulas importa:
--   SELECT → FROM → WHERE → ORDER BY → LIMIT

SELECT Nombre_Ciudad, Hora, Muertes, Causa_del_Accidente, Clima
FROM accidentes
WHERE Nombre_de_Estado = 'California'
ORDER BY Muertes DESC
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: Los accidentes más graves en la lluvia
-- ---------------------------------------------------------------------------
-- "De los accidentes que ocurrieron con lluvia, muéstrame los más mortales"

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Hora, Causa_del_Accidente
FROM accidentes
WHERE Clima = 'Rain'
ORDER BY Muertes DESC
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: Orden por múltiples columnas
-- ---------------------------------------------------------------------------
-- "Ordena por estado (A-Z) y dentro de cada estado, por muertes (mayor a menor)"

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Hora
FROM accidentes
ORDER BY Nombre_de_Estado ASC, Muertes DESC
LIMIT 30;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- Muestra los 10 accidentes con más vehículos automotores involucrados.
-- Muestra el estado, ciudad, Vehiculos_automotores y Muertes.
-- Ordena de mayor a menor por Vehiculos_automotores.



-- EJERCICIO 2:
-- ¿Cuáles son los 15 accidentes más graves (más muertes) en Texas?
-- Muestra ciudad, hora, muertes, causa y clima.



-- EJERCICIO 3:
-- Muestra los 20 accidentes más graves que ocurrieron de noche
-- (Luz = 'Dark - Not Lighted').
-- Ordena por muertes de mayor a menor.



-- EJERCICIO 4:
-- Muestra accidentes en Florida ordenados primero por mes (ASC)
-- y luego por día (ASC). Limita a 25.
-- (Así puedes ver los accidentes en orden cronológico)



-- EJERCICIO 5:
-- Muestra los 10 accidentes con más personas involucradas (columna Personas).
-- Muestra estado, ciudad, Personas, Muertes y Causa_del_Accidente.
-- Ordena por Personas de mayor a menor.



-- EJERCICIO 6:
-- Muestra los accidentes en zonas rurales (Rural_o_Urbano = 'Rural')
-- ordenados por muertes de mayor a menor. Limita a 15.
-- Muestra estado, calle, nombre de ruta, muertes y clima.



-- EJERCICIO 7:
-- Ordena TODOS los accidentes por estado (A-Z), luego por mes (1-12),
-- y luego por día (1-31). Limita a 30.
-- Así verás los accidentes en orden cronológico dentro de cada estado.
-- (Pista: ORDER BY Nombre_de_Estado ASC, Mes ASC, Dia ASC)



-- EJERCICIO 8 (Desafío):
-- ¿Cuáles son los 20 accidentes con más peatones involucrados?
-- Muestra estado, ciudad, peatones, personas y muertes.
-- Si hay empate en peatones, ordena por muertes de mayor a menor.



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   ORDER BY columna ASC    → Ordena de menor a mayor (A→Z, 0→9)
--   ORDER BY columna DESC   → Ordena de mayor a menor (Z→A, 9→0)
--   ORDER BY col1, col2     → Ordena por varias columnas
--
-- Orden de las cláusulas en SQL (¡IMPORTANTE!):
--
--   SELECT columnas          ← 1° Qué quiero ver
--   FROM tabla               ← 2° De dónde
--   WHERE condición          ← 3° Filtrar (opcional)
--   ORDER BY columna         ← 4° Ordenar (opcional)
--   LIMIT cantidad           ← 5° Limitar (opcional)
--
-- ➡️ Siguiente: 04_contando_y_agrupando.sql
-- ============================================================================
