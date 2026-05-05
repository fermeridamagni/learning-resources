-- ============================================================================
-- 📘 LECCIÓN 08: Columnas Calculadas, CASE y Alias
-- ============================================================================
--
-- Hasta ahora hemos mostrado las columnas tal como están en la base de datos.
-- Pero SQL te permite CREAR columnas nuevas con cálculos y transformaciones.
--
-- En esta lección aprenderás:
--   - Operaciones aritméticas (+, -, *, /)
--   - CASE WHEN: crear categorías personalizadas
--   - || : unir textos
--   - DISTINCT: valores únicos
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  COLUMNAS CALCULADAS                                       │
-- │                                                             │
-- │  Puedes hacer cálculos directamente en SELECT:              │
-- │                                                             │
-- │  SELECT precio * cantidad AS total    ← multiplicación      │
-- │  SELECT Personas - Muertes AS vivos   ← resta               │
-- │  SELECT col1 || ' ' || col2 AS combo  ← unir textos         │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: Operaciones aritméticas
-- ---------------------------------------------------------------------------
-- "¿Cuántas personas SOBREVIVIERON en cada accidente?"
--
-- Personas = total involucradas. Muertes = fallecidas.
-- Sobrevivientes = Personas - Muertes

SELECT 
    Nombre_de_Estado,
    Nombre_Ciudad,
    Personas,
    Muertes,
    (Personas - Muertes) AS Sobrevivientes
FROM accidentes
ORDER BY Personas DESC
LIMIT 20;

-- 📝 La columna "Sobrevivientes" no existe en la base de datos.
--    La CREAMOS con un cálculo.


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: Porcentaje de mortalidad
-- ---------------------------------------------------------------------------
-- "¿Qué porcentaje de las personas involucradas murieron?"
--
-- Porcentaje = (Muertes / Personas) × 100
-- Usamos ROUND para redondear y CAST para convertir a decimal.

SELECT 
    Nombre_de_Estado,
    Nombre_Ciudad,
    Personas,
    Muertes,
    ROUND(CAST(Muertes AS REAL) / Personas * 100, 1) AS porcentaje_mortalidad
FROM accidentes
WHERE Personas > 0
ORDER BY porcentaje_mortalidad DESC, Personas DESC
LIMIT 20;

-- 💡 CAST(Muertes AS REAL) convierte el número entero a decimal.
--    Sin esto, 1/3 = 0 (división entera). Con CAST, 1/3 = 0.333...


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: Concatenar textos con ||
-- ---------------------------------------------------------------------------
-- "Crea una columna que muestre 'Ciudad, Estado'"
--
-- || es el operador para UNIR textos en SQL.

SELECT 
    Nombre_Ciudad || ', ' || Nombre_de_Estado AS ubicacion,
    Hora || ':' || printf('%02d', Minuto) AS hora_formato,
    Muertes
FROM accidentes
WHERE Nombre_Ciudad != 'NOT APPLICABLE'
ORDER BY Muertes DESC
LIMIT 15;

-- 📝 printf('%02d', Minuto) formatea el minuto con 2 dígitos (5 → 05).


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: CASE WHEN — Crear categorías
-- ---------------------------------------------------------------------------
-- CASE WHEN es como un IF/ELSE: "Si se cumple esto, pon este valor"
--
-- "Clasifica la hora del accidente en Mañana/Tarde/Noche/Madrugada"
--
--   CASE
--     WHEN condición1 THEN valor1
--     WHEN condición2 THEN valor2
--     ELSE valor_por_defecto
--   END

SELECT 
    Nombre_de_Estado,
    Hora,
    CASE
        WHEN Hora BETWEEN 6 AND 11  THEN 'Mañana'
        WHEN Hora BETWEEN 12 AND 17 THEN 'Tarde'
        WHEN Hora BETWEEN 18 AND 23 THEN 'Noche'
        ELSE 'Madrugada'
    END AS periodo_del_dia,
    Muertes
FROM accidentes
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: CASE WHEN + GROUP BY — Análisis por categorías
-- ---------------------------------------------------------------------------
-- "¿En qué periodo del día ocurren más accidentes y muertes?"
--
-- Combinamos CASE para crear la categoría con GROUP BY para agrupar.

SELECT 
    CASE
        WHEN Hora BETWEEN 6 AND 11  THEN '1. Mañana (6-11)'
        WHEN Hora BETWEEN 12 AND 17 THEN '2. Tarde (12-17)'
        WHEN Hora BETWEEN 18 AND 23 THEN '3. Noche (18-23)'
        ELSE '4. Madrugada (0-5)'
    END AS periodo_del_dia,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY periodo_del_dia
ORDER BY periodo_del_dia;

-- 🤔 ¿Cuál es el periodo más peligroso?


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: CASE para clasificar gravedad
-- ---------------------------------------------------------------------------
-- "Clasifica cada accidente por su gravedad según el número de muertes"

SELECT 
    Nombre_de_Estado,
    Nombre_Ciudad,
    Muertes,
    CASE
        WHEN Muertes = 1 THEN 'Baja'
        WHEN Muertes BETWEEN 2 AND 3 THEN 'Media'
        WHEN Muertes BETWEEN 4 AND 5 THEN 'Alta'
        ELSE 'Muy Alta'
    END AS gravedad,
    Causa_del_Accidente
FROM accidentes
ORDER BY Muertes DESC
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: Conteo por categorías de gravedad
-- ---------------------------------------------------------------------------
-- "¿Cuántos accidentes hay de cada nivel de gravedad?"

SELECT 
    CASE
        WHEN Muertes = 1 THEN '1 - Baja'
        WHEN Muertes BETWEEN 2 AND 3 THEN '2 - Media'
        WHEN Muertes BETWEEN 4 AND 5 THEN '3 - Alta'
        ELSE '4 - Muy Alta'
    END AS gravedad,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM accidentes), 2) AS porcentaje
FROM accidentes
GROUP BY gravedad
ORDER BY gravedad;

-- 💡 Nota cómo usamos una subconsulta para calcular el porcentaje
--    respecto al total de accidentes.


-- ---------------------------------------------------------------------------
-- EJEMPLO 8: DISTINCT — Valores únicos
-- ---------------------------------------------------------------------------
-- "¿Cuántos estados diferentes hay en el dataset?"
--
-- DISTINCT elimina duplicados.

SELECT COUNT(DISTINCT Nombre_de_Estado) AS total_estados
FROM accidentes;

-- "¿Cuáles son todos los tipos de clima registrados?"
SELECT DISTINCT Clima
FROM accidentes
ORDER BY Clima;

-- "¿Cuáles son todas las condiciones de luz?"
SELECT DISTINCT Luz
FROM accidentes
ORDER BY Luz;


-- ---------------------------------------------------------------------------
-- EJEMPLO 9: CASE en zona rural/urbana con conteo
-- ---------------------------------------------------------------------------
-- "Compara accidentes por peligro según zona"

SELECT 
    Rural_o_Urbano,
    COUNT(*) AS total,
    SUM(CASE WHEN Muertes = 1 THEN 1 ELSE 0 END) AS una_muerte,
    SUM(CASE WHEN Muertes >= 2 THEN 1 ELSE 0 END) AS multiples_muertes,
    ROUND(100.0 * SUM(CASE WHEN Muertes >= 2 THEN 1 ELSE 0 END) / COUNT(*), 2) AS pct_multiples
FROM accidentes
GROUP BY Rural_o_Urbano;

-- 📝 Aquí usamos CASE dentro de SUM — un truco poderoso.
--    CASE retorna 1 o 0, y SUM cuenta cuántos unos hay.
--    Es como contar con una condición.


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- Crea una columna que muestre "Ubicación" como "Calle, Ciudad, Estado"
-- Muestra también las muertes. Limita a 15 resultados.



-- EJERCICIO 2:
-- Clasifica los accidentes por clima en categorías:
--   'Clear' o 'Cloudy' → 'Buen Clima'
--   'Rain' → 'Lluvia'
--   'Snow' o 'Blowing Snow' → 'Nieve'
--   Todo lo demás → 'Otro'
-- Cuenta cuántos accidentes hay en cada categoría.



-- EJERCICIO 3:
-- Para cada estado, calcula el porcentaje de accidentes que ocurrieron
-- en zona rural. Muestra estado, total accidentes, accidentes rurales,
-- y el porcentaje. Ordena por porcentaje rural descendente.
-- (Pista: usa SUM(CASE WHEN Rural_o_Urbano = 'Rural' THEN 1 ELSE 0 END))



-- EJERCICIO 4:
-- ¿Cuántos valores DISTINTOS hay en la columna Causa_del_Accidente?
-- Luego, muéstralos todos ordenados alfabéticamente.



-- EJERCICIO 5:
-- Calcula para cada accidente el "tiempo de respuesta" en minutos.
-- Tiempo de respuesta = (Hora_Llegada * 60 + Minuto_Llegada)
--                      - (Hora_Notificacion * 60 + Minuto_Notificacion)
-- Muestra estado, ciudad, muertes, y el tiempo de respuesta.
-- Filtra solo los que tienen tiempos válidos (excluyendo Hora = 99).
-- Ordena por tiempo de respuesta descendente. Limita a 20.
-- (Pista: WHERE Hora_Notificacion != 99 AND Hora_Llegada != 99)



-- EJERCICIO 6:
-- Clasifica las calles en categorías según el tipo de ruta:
--   Ruta 1 → 'Interstate'
--   Ruta 2 → 'US Highway'
--   Ruta 3 → 'State Highway'
--   Ruta 4 → 'County Road'
--   Todo lo demás → 'Otra'
-- Muestra la categoría, total de accidentes, total de muertes y
-- el promedio de muertes. Ordena por total de accidentes DESC.



-- EJERCICIO 7:
-- Muestra los valores DISTINTOS de la columna Tipo_de_Accidente.
-- Luego, para cada tipo, muestra cuántos accidentes hay y qué
-- porcentaje del total representan. Ordena por porcentaje DESC.
-- (Pista: ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM accidentes), 2))



-- EJERCICIO 8 (Desafío):
-- Crea un resumen que muestre, para cada estado con más de 500 accidentes:
-- - Nombre del estado
-- - Total de accidentes
-- - Total de muertes
-- - Porcentaje de accidentes nocturnos (Hora >= 18 OR Hora < 6)
-- - Clasificación: "Muy Peligroso" si promedio muertes > 1.15, "Peligroso" si no
-- Ordena por total de muertes descendente.



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   Operaciones:   +, -, *, /                    → Cálculos numéricos
--   ||                                            → Unir textos
--   CAST(col AS REAL)                             → Convertir tipo de dato
--   ROUND(valor, decimales)                       → Redondear
--
--   CASE WHEN cond THEN val ELSE val END          → Crear categorías
--   SUM(CASE WHEN cond THEN 1 ELSE 0 END)         → Contar con condición
--
--   DISTINCT col                                  → Valores únicos
--   COUNT(DISTINCT col)                           → Contar valores únicos
--
-- ➡️ Siguiente: 09_proyecto_final.sql
-- ============================================================================
