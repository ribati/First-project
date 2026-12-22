$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$tmp = New-Item -ItemType Directory -Path (Join-Path ([IO.Path]::GetTempPath()) ([guid]::NewGuid().ToString()))
Push-Location $tmp.FullName
try {
    Copy-Item "$root\*.cpp","$root\*.h","$PSScriptRoot\Audit.h" .
    Copy-Item "$PSScriptRoot\Runner.inc" Runner.cpp
    $flags = '-std=c++17','-Wall','-Wextra','-Wpedantic','-Werror'
    $sources = 'Battle.cpp','Character.cpp','Hero.cpp','Monster.cpp','Dragon.cpp'
    g++ @flags @sources main.cpp -o arena.exe
    if ($LASTEXITCODE) { throw 'Compilation du jeu' }
    '0' | .\arena.exe
    if ($LASTEXITCODE) { throw 'Lancement du jeu' }
    $menu = @('bad','1','0','0') | .\arena.exe --en
    if ($LASTEXITCODE -or !($menu -match 'Invalid choice') -or !($menu -match 'Opponent') -or !($menu -match 'Goodbye')) { throw 'English menu' }
    $duel = @('2','3','3','3','3','3','0') | .\arena.exe --en
    if ($LASTEXITCODE -or !($duel -match 'Winner : Player 1') -or ($duel -match 'End of input')) { throw 'English duel' }
    $room = '3' | .\arena.exe --en
    if ($LASTEXITCODE -or !($room -match 'Dungeon : room 1/3') -or !($room -match 'End of input')) { throw 'English dungeon' }
    # Instrumentation uniquement sur les copies temporaires.
    (Get-Content Character.h).Replace('class Character {','#include "Audit.h"
class Character : public Audit {') | Set-Content Character.h -Encoding ascii
    (Get-Content Random.h).Replace('#include <random>','#include "Audit.h"').Replace('static std::mt19937 moteur(std::random_device{}());','auto& moteur = engine;') | Set-Content Random.h -Encoding ascii
    (Get-Content Monster.cpp).Replace('return 3 * getMagicPower();','return coefficient * getMagicPower();') | Set-Content Monster.cpp -Encoding ascii
    (Get-Content Hero.cpp).Replace('return 4 * getMagicPower();','return heroFactor * getMagicPower();') | Set-Content Hero.cpp -Encoding ascii
    g++ @flags @sources Runner.cpp -o test.exe
    if ($LASTEXITCODE) { throw 'Compilation des tests' }
    .\test.exe
    if ($LASTEXITCODE) { throw 'Tests en echec' }
} finally {
    Pop-Location
    Remove-Item -LiteralPath $tmp.FullName -Recurse -Force
}

