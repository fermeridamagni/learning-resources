# 📖 Diccionario de Columnas

Este archivo explica qué significa **cada columna** de la tabla `accidentes`.
Consúltalo cuando no entiendas qué representa un dato.

---

## Identificación del Accidente

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Estado` | INTEGER | Código numérico del estado (1 = Alabama, 6 = California, etc.) |
| `Nombre_de_Estado` | TEXT | Nombre del estado donde ocurrió el accidente |
| `Numero_de_Caso` | INTEGER | Número único que identifica cada accidente |

---

## Personas Involucradas

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Peatones` | INTEGER | Número de peatones involucrados |
| `Personas_no_en_vehiculos_transportadas` | INTEGER | Personas fuera de vehículos en movimiento |
| `Vehiculos_automotores` | INTEGER | Cantidad de vehículos en movimiento involucrados |
| `Vehiculos_estacionados` | INTEGER | Cantidad de vehículos estacionados involucrados |
| `Personas` | INTEGER | Total de personas involucradas |
| `Personas_en_Vehiculo` | INTEGER | Personas dentro de vehículos |
| `Muertes` | INTEGER | **Número de personas fallecidas** en el accidente |

---

## Ubicación Geográfica

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Condado` | INTEGER | Código numérico del condado |
| `Nombre_Condado` | TEXT | Nombre del condado (ej: "LOS ANGELES (37)") |
| `Ciudad` | INTEGER | Código numérico de la ciudad |
| `Nombre_Ciudad` | TEXT | Nombre de la ciudad (ej: "LOS ANGELES") |
| `Latitud` | REAL | Coordenada de latitud del accidente |
| `Longitud` | REAL | Coordenada de longitud del accidente |

---

## Fecha y Hora

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Mes` | INTEGER | Número del mes (1 = Enero, 12 = Diciembre) |
| `Nombre_Mes` | TEXT | Nombre del mes en inglés (January, February...) |
| `Dia` | INTEGER | Día del mes (1-31) |
| `Nombre_Dia` | INTEGER | Día del año (1-365) |
| `Ano` | INTEGER | Año del accidente (2022) |
| `Hora` | INTEGER | Hora del accidente (0-23, formato 24h) |
| `Minuto` | INTEGER | Minuto del accidente (0-59) |
| `Hora_Notificacion` | INTEGER | Hora en que se notificó a emergencias |
| `Minuto_Notificacion` | INTEGER | Minuto de la notificación |
| `Hora_Llegada` | INTEGER | Hora de llegada de servicios de emergencia |
| `Minuto_Llegada` | INTEGER | Minuto de llegada |

> **Nota:** Los valores `99` en horas/minutos significan "dato desconocido".

---

## Información de la Calle

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Calle` | TEXT | Nombre de la calle donde ocurrió |
| `Ruta` | INTEGER | Tipo de ruta (1=Interstate, 2=US Highway, 3=State Highway, etc.) |
| `Nombre_Ruta` | TEXT | Categoría de la ruta (Interstate, US Highway, State Highway, County Road, Local Street) |
| `Rural_o_Urbano` | TEXT | Si la zona es "Rural" o "Urban" |
| `Sistema_Funcional` | TEXT | Clasificación funcional de la vía |
| `Dueno_Calle` | TEXT | Quién es responsable de la calle |
| `Sistema_Nacional_Carreteras` | INTEGER | Si es parte del sistema nacional (0=No, 1=Sí) |
| `Jurisdiccion_Especial` | TEXT | Jurisdicción especial si aplica |
| `Milla` | REAL | Punto de la milla donde ocurrió |

---

## Condiciones del Accidente

| Columna | Tipo | Descripción |
|---------|------|-------------|
| `Causa_del_Accidente` | TEXT | Qué causó el accidente (ej: "Motor Vehicle In-Transport", "Tree", "Pedestrian") |
| `Tipo_de_Accidente` | TEXT | Tipo de colisión (ej: "Angle", "Front-to-Front", "Sideswipe") |
| `Tipo_Interseccion` | TEXT | Tipo de intersección (ej: "T-Intersection", "Four-Way Intersection", "Not an Intersection") |
| `Lugar_en_la_calle` | TEXT | Dónde exactamente en la calle (ej: "On Roadway", "On Roadside") |
| `Zona_de_Trabajo` | TEXT | Si había zona de construcción |
| `Luz` | TEXT | Condición de iluminación (ej: "Daylight", "Dark - Not Lighted", "Dawn") |
| `Clima` | TEXT | Condición climática (ej: "Clear", "Rain", "Snow", "Fog") |
| `Autobus_Escolar` | TEXT | Si un autobús escolar estaba involucrado |
| `Cruce_de_Trenes` | TEXT | Identificador de cruce de trenes si aplica |
