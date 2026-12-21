#include "Guardado.h"

#include "../Tile/DefTile.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <random>
#include <sstream>

namespace fs = std::filesystem;

namespace
{
    const std::string CARPETA = "saves";
    constexpr int VERSION = 1;   // subir cuando cambie el formato

    std::string rutaDe(int id)
    {
        return CARPETA + "/partida_" + std::to_string(id) + ".sav";
    }

    // Convierte texto a un valor sin lanzar excepciones
    template <typename T>
    bool leer(const std::string& texto, T& salida)
    {
        std::istringstream in(texto);
        in >> salida;
        return !in.fail();
    }
}

bool Guardado::guardar(const EstadoPartida& estado)
{
    std::error_code ec;
    fs::create_directories(CARPETA, ec);
    if (ec) return false;

    // Se escribe a un temporal y después se renombra: si el programa se cierra a la mitad,
    // el archivo anterior queda intacto en vez de quedar cortado.
    const std::string destino = rutaDe(estado.id);
    const std::string temporal = destino + ".tmp";

    std::string nombre = estado.nombre;
    std::replace(nombre.begin(), nombre.end(), '\n', ' ');
    std::replace(nombre.begin(), nombre.end(), '\r', ' ');

    {
        std::ofstream f(temporal, std::ios::trunc);
        if (!f) return false;

        f << std::setprecision(9);   // para que los decimales de las posiciones no pierdan precisión
        f << "version=" << VERSION << "\n"
          << "id=" << estado.id << "\n"
          << "nombre=" << nombre << "\n"
          << "semilla=" << estado.semilla << "\n"
          << "generacion=" << estado.versionGeneracion << "\n"
          << "ubicacion=" << static_cast<int>(estado.ubicacion) << "\n"
          << "planeta=" << estado.planetaActual << "\n"
          << "aterrizada=" << (estado.naveAterrizada ? 1 : 0) << "\n"
          << "nave=" << estado.posNave.x << " " << estado.posNave.y << "\n"
          << "angulo=" << estado.anguloNave << "\n"
          << "motor=" << estado.datosNave.nivelMotor << "\n"
          << "maniobra=" << estado.datosNave.nivelManiobra << "\n"
          << "celda=" << estado.posSuperficie.x << " " << estado.posSuperficie.y << "\n"
          << "aterrizaje=" << estado.celdaAterrizaje.x << " " << estado.celdaAterrizaje.y << "\n";

        for (const auto& par : estado.cambiosPorPlaneta)
            for (const CambioTile& c : par.second)
                f << "cambio=" << par.first << " " << c.celda.x << " " << c.celda.y << " "
                  << static_cast<int>(c.nuevo) << "\n";

        for (const auto& par : estado.cambiosNave)
            for (const CambioTile& c : par.second)
                f << "cambionave=" << par.first << " " << c.celda.x << " " << c.celda.y << " "
                  << static_cast<int>(c.nuevo) << "\n";

        f.flush();
        if (!f) return false;
    }

    fs::rename(temporal, destino, ec);
    if (ec)
    {
        std::error_code ignorar;
        fs::remove(temporal, ignorar);
        return false;
    }
    return true;
}

bool Guardado::cargar(const std::string& ruta, EstadoPartida& salida)
{
    std::ifstream f(ruta);
    if (!f) return false;

    EstadoPartida e;
    int version = 0;
    bool tieneId = false;

    std::string linea;
    while (std::getline(f, linea))
    {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();

        const size_t igual = linea.find('=');
        if (igual == std::string::npos) continue;

        const std::string clave = linea.substr(0, igual);
        const std::string valor = linea.substr(igual + 1);
        bool ok = true;

        if (clave == "version")      ok = leer(valor, version);
        else if (clave == "id")      { ok = leer(valor, e.id); tieneId = ok; }
        else if (clave == "nombre")  e.nombre = valor;
        else if (clave == "semilla") ok = leer(valor, e.semilla);
        else if (clave == "planeta") ok = leer(valor, e.planetaActual);
        else if (clave == "ubicacion")
        {
            int u = 0;
            ok = leer(valor, u) && u >= 0 && u <= 2;
            if (ok) e.ubicacion = static_cast<Ubicacion>(u);
        }
        else if (clave == "aterrizada")
        {
            int v = 0;
            ok = leer(valor, v);
            if (ok) e.naveAterrizada = (v != 0);
        }
        else if (clave == "generacion") ok = leer(valor, e.versionGeneracion);
        else if (clave == "angulo")     ok = leer(valor, e.anguloNave);
        else if (clave == "motor")      ok = leer(valor, e.datosNave.nivelMotor);
        else if (clave == "maniobra")   ok = leer(valor, e.datosNave.nivelManiobra);
        else if (clave == "aterrizaje")
        {
            std::istringstream in(valor);
            in >> e.celdaAterrizaje.x >> e.celdaAterrizaje.y;
            ok = !in.fail();
        }
        else if (clave == "cambio")
        {
            std::istringstream in(valor);
            int planeta = 0, x = 0, y = 0, tipo = 0;
            in >> planeta >> x >> y >> tipo;
            ok = !in.fail() && tipoValido(tipo);
            if (ok) e.cambiosPorPlaneta[planeta].push_back(CambioTile{Celda{x, y}, static_cast<TipoTile>(tipo)});
        }
        else if (clave == "cambionave")
        {
            std::istringstream in(valor);
            int nave = 0, x = 0, y = 0, tipo = 0;
            in >> nave >> x >> y >> tipo;
            ok = !in.fail() && tipoValido(tipo);
            if (ok) e.cambiosNave[nave].push_back(CambioTile{Celda{x, y}, static_cast<TipoTile>(tipo)});
        }
        else if (clave == "celda")
        {
            std::istringstream in(valor);
            in >> e.posSuperficie.x >> e.posSuperficie.y;
            ok = !in.fail();
        }
        else if (clave == "nave")
        {
            std::istringstream in(valor);
            in >> e.posNave.x >> e.posNave.y;
            ok = !in.fail();
        }
        // una clave desconocida se ignora

        if (!ok) return false;
    }

    if (version < 1 || version > VERSION || !tieneId) return false;

    salida = e;
    return true;
}

std::vector<EstadoPartida> Guardado::cargarTodas()
{
    std::vector<EstadoPartida> partidas;

    std::error_code ec;
    fs::directory_iterator it(CARPETA, ec);
    if (ec) return partidas;   // la carpeta todavía no existe: no hay partidas

    for (const fs::directory_iterator fin; it != fin; it.increment(ec))
    {
        if (ec) break;
        if (!it->is_regular_file(ec) || it->path().extension() != ".sav") continue;

        EstadoPartida e;
        if (cargar(it->path().string(), e)) partidas.push_back(e);
    }

    std::sort(partidas.begin(), partidas.end(),
        [](const EstadoPartida& a, const EstadoPartida& b) { return a.id < b.id; });
    return partidas;
}

bool Guardado::borrar(int id)
{
    std::error_code ec;
    fs::remove(rutaDe(id), ec);
    return !ec;
}

bool Guardado::crearNueva(EstadoPartida& salida)
{
    int id = 1;
    for (const EstadoPartida& p : cargarTodas()) id = std::max(id, p.id + 1);

    // Por si hay un archivo dañado con ese número: no pisarlo
    std::error_code ec;
    while (fs::exists(rutaDe(id), ec)) id++;

    EstadoPartida e;
    e.id = id;
    e.nombre = "Partida " + std::to_string(id);
    e.semilla = std::random_device{}();

    if (!guardar(e)) return false;

    salida = e;
    return true;
}