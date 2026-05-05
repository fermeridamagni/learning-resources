-- ============================================================================
-- 📘 LECCIÓN 06: Filtros Avanzados
-- ============================================================================
--
-- Ya sabes usar WHERE con =, >, <, etc. Ahora vamos a ver filtros más
-- poderosos que te permiten hacer búsquedas más precisas:
--
--   AND       → Ambas condiciones deben ser verdaderas
--   OR        → Al menos una condición debe ser verdadera
--   IN        → El valor está en una lista
--   BETWEEN   → El valor está en un rango
--   LIKE      → Búsqueda por patrón (texto parcial)
--   NOT       → Niega una condición
--   IS NULL   → El valor está vacío
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  PIENSA EN FILTROS COMO PREGUNTAS:                         │
-- │                                                             │
-- │  AND     = "¿Es de Texas Y ocurrió de noche?"              │
-- │  OR      = "¿Es de Texas O de California?"                 │
-- │  IN      = "¿Es de Texas, California O Florida?"           │
-- │  BETWEEN = "¿Ocurrió entre las 6pm y 11pm?"                │
-- │  LIKE    = "¿El nombre contiene 'HIGHWAY'?"                │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: AND — Múltiples condiciones que TODAS deben cumplirse
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes en Texas que ocurrieron de noche con lluvia"
--
-- Las 3 condiciones deben ser verdaderas al mismo tiempo.

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Clima, Luz, Muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
  AND Clima = 'Rain'
  AND Luz = 'Dark - Not Lighted'
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: OR — Al menos UNA condición debe cumplirse
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que ocurrieron en Texas O en California"
--
-- Basta con que UNA condición sea verdadera.

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Causa_del_Accidente
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
   OR Nombre_de_Estado = 'California'
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: IN — Valores dentro de una lista
-- ---------------------------------------------------------------------------
-- IN es un atajo para escribir muchos OR.
-- En vez de: WHERE estado = 'Texas' OR estado = 'California' OR estado = 'Florida'
-- Puedes escribir: WHERE estado IN ('Texas', 'California', 'Florida')
--
-- "Muéstrame accidentes de los 5 estados con más accidentes"

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Clima
FROM accidentes
WHERE Nombre_de_Estado IN ('California', 'Texas', 'Florida', 'Georgia', 'North Carolina')
ORDER BY Muertes DESC
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: NOT IN — Valores que NO están en la lista
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que NO ocurrieron en condiciones claras"

SELECT Nombre_de_Estado, Clima, Muertes
FROM accidentes
WHERE Clima NOT IN ('Clear', 'Cloudy')
ORDER BY Muertes DESC
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: BETWEEN — Valores en un rango
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes que ocurrieron entre las 6pm (18) y 11pm (23)"
--
-- BETWEEN incluye ambos extremos: >= 18 AND <= 23

SELECT Nombre_de_Estado, Nombre_Ciudad, Hora, Minuto, Muertes
FROM accidentes
WHERE Hora BETWEEN 18 AND 23
ORDER BY Muertes DESC
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: LIKE — Búsqueda por patrón de texto
-- ---------------------------------------------------------------------------
-- LIKE busca texto que coincida con un patrón:
--   %   = Cualquier número de caracteres (incluyendo cero)
--   _   = Exactamente un carácter
--
-- 'I%'      → Empieza con I  (Interstate, Illinois...)
-- '%HIGHWAY%' → Contiene HIGHWAY en cualquier parte
-- 'New%'    → Empieza con New (New York, New Jersey...)

-- "Muéstrame accidentes en calles que contienen 'HIGHWAY'"
SELECT Nombre_de_Estado, Calle, Nombre_Ruta, Muertes
FROM accidentes
WHERE Calle LIKE '%HIGHWAY%'
LIMIT 15;


-- "Muéstrame accidentes en estados que empiezan con 'New'"
SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes
FROM accidentes
WHERE Nombre_de_Estado LIKE 'New%'
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: Combinando AND y OR con paréntesis
-- ---------------------------------------------------------------------------
-- ⚠️ CUIDADO: AND se evalúa antes que OR (como × se evalúa antes que +).
--    Usa paréntesis para ser explícito.
--
-- "Muéstrame accidentes graves (≥3 muertes) en Texas o California"
--
-- SIN paréntesis (❌ puede dar resultados incorrectos):
--   WHERE Muertes >= 3 AND Nombre_de_Estado = 'Texas' OR Nombre_de_Estado = 'California'
--   Esto se lee como: (Muertes>=3 Y Texas) O (California sin filtro)
--
-- CON paréntesis (✅ correcto):

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Causa_del_Accidente
FROM accidentes
WHERE Muertes >= 3
  AND (Nombre_de_Estado = 'Texas' OR Nombre_de_Estado = 'California')
ORDER BY Muertes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 8: NOT LIKE — Excluir patrones
-- ---------------------------------------------------------------------------
-- "Muéstrame causas de accidente que NO involucran vehículos en transporte"

SELECT Causa_del_Accidente, COUNT(*) AS total
FROM accidentes
WHERE Causa_del_Accidente NOT LIKE '%Motor Vehicle%'
GROUP BY Causa_del_Accidente
ORDER BY total DESC
LIMIT 15;


-- ---------------------------------------------------------------------------
-- EJEMPLO 9: Combinación completa
-- ---------------------------------------------------------------------------
-- "Accidentes nocturnos en zona urbana con clima adverso en los 3 estados
--  más poblados"

SELECT 
    Nombre_de_Estado,
    Nombre_Ciudad,
    Hora,
    Clima,
    Luz,
    Muertes
FROM accidentes
WHERE Nombre_de_Estado IN ('California', 'Texas', 'Florida')
  AND Rural_o_Urbano = 'Urban'
  AND Hora BETWEEN 20 AND 23
  AND Clima NOT IN ('Clear', 'Cloudy')
ORDER BY Muertes DESC
LIMIT 20;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- ¿Cuántos accidentes ocurrieron en zonas rurales CON nieve o lluvia?
-- (Pista: Rural_o_Urbano = 'Rural' AND Clima IN ('Snow', 'Rain'))



-- EJERCICIO 2:
-- Muestra los accidentes donde la calle contiene la palabra "INTERSTATE"
-- o la palabra "HIGHWAY". ¿Cuántos hay? (Usa LIKE y OR)



-- EJERCICIO 3:
-- ¿Cuántos accidentes con 2 o más muertes ocurrieron entre las 0:00 y 5:00
-- de la mañana? (Usa BETWEEN y AND)



-- EJERCICIO 4:
-- Muestra el conteo de accidentes por estado, pero solo para los estados
-- que empiezan con la letra "M". Ordena de mayor a menor.
-- (Pista: usa LIKE 'M%' en WHERE antes de GROUP BY)



-- EJERCICIO 5:
-- Muestra accidentes que ocurrieron en intersecciones de 4 vías
-- (Tipo_Interseccion = 'Four-Way Intersection') con más de 1 muerte.
-- Muestra estado, ciudad, muertes, hora y clima. Limita a 20.



-- EJERCICIO 6:
-- ¿Cuántos accidentes ocurrieron en calles cuyo nombre empieza con "I-"?
-- (Son Interestatales como I-95, I-10, I-35, etc.)
-- (Pista: WHERE Calle LIKE 'I-%')



-- EJERCICIO 7:
-- Muestra accidentes que NO ocurrieron en los 5 estados más grandes
-- (California, Texas, Florida, New York, Georgia), que tuvieron
-- 3 o más muertes y ocurrieron con niebla (Clima = 'Fog').
-- Muestra estado, ciudad, muertes, hora y luz.
-- (Pista: usa NOT IN para excluir los estados)



-- EJERCICIO 8 (Desafío):
-- ¿Cuáles son las 10 causas de accidente más comunes en accidentes
-- nocturnos (Hora >= 20 OR Hora <= 5) en zonas urbanas con lluvia?
-- Muestra causa, total de accidentes y total de muertes.



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   AND               → Ambas condiciones deben cumplirse
--   OR                → Al menos una debe cumplirse
--   IN (val1, val2)   → El valor está en la lista
--   NOT IN (...)      → El valor NO está en la lista
--   BETWEEN a AND b   → El valor está entre a y b (incluye ambos)
--   LIKE 'patrón'     → Busca texto con patrón
--     %               → Cualquier cantidad de caracteres
--     _               → Exactamente un carácter
--   NOT LIKE           → NO coincide con el patrón
--   (...)             → Paréntesis para agrupar condiciones
--
-- ⚠️ REGLA DE ORO: Siempre usa paréntesis cuando mezcles AND y OR.
--    Esto evita errores lógicos difíciles de encontrar.
--
-- ➡️ Siguiente: 07_having_y_subconsultas.sql
-- ============================================================================
