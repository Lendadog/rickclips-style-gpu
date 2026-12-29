$ErrorActionPreference='Stop'
$env:SKILL=$PSScriptRoot
$dir=Join-Path $PSScriptRoot 'cpp'
$acao=$args[0]
$opcoes=@($args | Select-Object -Skip 2)
if(!$acao){
 Write-Output 'historia.bat verificar | nova PROJETO [--de simples|otis|emus|niagara|niagara-v2] | voz PROJETO WAV | som PROJETO | medir PROJETO'
 Write-Output 'historia.bat quadro PROJETO A:54 | comparar PROJETO A:54 3 | prova PROJETO A:20,54 B:150'
 Write-Output 'historia.bat rascunho PROJETO | previa720 PROJETO | final PROJETO [--so B] [--saida MP4] [--cpu]'
 exit 0
}
if($acao -ne 'verificar'){
 if(!$args[1]){throw 'Informe a pasta do projeto.'}
 $pasta=$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($args[1])
}
if($acao -eq 'nova'){
 if(Test-Path -LiteralPath $pasta){throw 'A pasta ja existe.'}
 $modelo=if($opcoes[0] -eq '--de'){$opcoes[1]}else{'simples'}
 if($modelo -notin 'simples','otis','emus','niagara','niagara-v2'){throw 'Modelo invalido.'}
 Copy-Item -Recurse -LiteralPath (Join-Path $PSScriptRoot "modelos/$modelo") -Destination $pasta
 Write-Output "Projeto criado em $pasta"
 exit 0
}
$env:RICK_DEVICE=if($opcoes -contains '--cpu'){'cpu'}else{'gpu'}
$opcoes=@($opcoes|Where-Object {$_ -ne '--cpu'})
if(!$env:NUCLEOS){$env:NUCLEOS=[Environment]::ProcessorCount}
if([int]$env:NUCLEOS -lt 1 -or [int]$env:NUCLEOS -gt 128){throw 'NUCLEOS fora do limite.'}
if(!(Get-Command g++.exe -ErrorAction SilentlyContinue)){
 $gcc=Get-Item "$env:USERPROFILE/AppData/Local/Microsoft/WinGet/Packages/BrechtSanders*/mingw64/bin/g++.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
 if(!$gcc){throw 'Falta g++ do WinLibs.'}
 $env:PATH=$gcc.DirectoryName+';'+$env:PATH
}
if(!(Get-Command ffmpeg.exe -ErrorAction SilentlyContinue)){
 $ff=Get-Item "$env:USERPROFILE/AppData/Local/Microsoft/WinGet/Packages/Gyan.FFmpeg*/ffmpeg*/bin/ffmpeg.exe" -ErrorAction SilentlyContinue|Select-Object -First 1
 if(!$ff){throw 'Falta FFmpeg.'}
 $env:PATH=$ff.DirectoryName+';'+$env:PATH
}
$flags=@('-std=c++20','-march=x86-64-v2','-O2','-fno-tree-vectorize','-mstackrealign','-Wl,--stack,33554432','-ffp-contract=fast','-fno-math-errno','-pthread','-static','-I',$dir,'-fmax-errors=4')
if($acao -eq 'verificar'){
 $pasta=(Get-Location).Path
 $fontes=@((Join-Path $dir 'teste.cpp'))
 $base='verificar'
}else{
 if($acao -notin 'prova','cenario','som','voz','medir','rascunho','previa720','final','quadro','comparar','compilar'){throw 'Comando desconhecido.'}
 $fonte=Join-Path $pasta 'historia.cpp'
 if(!(Test-Path -LiteralPath $fonte)){throw "Falta $fonte"}
 $fontes=@($fonte)
 if((Test-Path -LiteralPath (Join-Path $pasta 'motor.cpp')) -and ((Get-Content -LiteralPath $fonte -Raw) -notmatch 'include\s+[<"]historia.hpp')){
  $fontes=@((Join-Path $pasta 'motor.cpp'),$fonte)
  if(Test-Path -LiteralPath (Join-Path $pasta 'musica.cpp')){$fontes+=Join-Path $pasta 'musica.cpp'}
 }
 $base='filme'
}
$cache=Join-Path $pasta '_obra-gpu'
[void][IO.Directory]::CreateDirectory($cache)
$exe=Join-Path $cache "$base.exe"
$deps=@(Get-ChildItem -LiteralPath $dir -File)+@(Get-ChildItem -LiteralPath $pasta -File|Where-Object Extension -in '.cpp','.h','.hpp','.inl')+@(Get-Item -LiteralPath $PSCommandPath)
$stamp=($deps|Sort-Object -Property LastWriteTimeUtc -Descending|Select-Object -First 1).LastWriteTimeUtc
if(!(Test-Path -LiteralPath $exe) -or (Get-Item -LiteralPath $exe).LastWriteTimeUtc -lt $stamp){
 Write-Output "Compilando $base..."
 & g++.exe @flags @fontes -o $exe
 if($LASTEXITCODE){throw 'Erro de compilacao.'}
}
if($acao -eq 'compilar'){exit 0}
if($acao -eq 'verificar'){& $exe;exit $LASTEXITCODE}
if($acao -eq 'comparar' -and $env:RICK_DEVICE -eq 'cpu'){throw 'O comparativo usa as duas versoes. Remova --cpu.'}
if($acao -in 'final','rascunho','previa720' -and $opcoes -notcontains '--saida'){
 $sufixo=if($acao -eq 'final'){'-FullHD'}elseif($acao -eq 'previa720'){'-previa720'}else{'-rascunho'}
 $opcoes+=@('--saida',(Join-Path $pasta ((Split-Path -Leaf $pasta)+'-'+$env:RICK_DEVICE+$sufixo+'.mp4')))
}
& $exe $acao $pasta @opcoes
if($LASTEXITCODE){exit $LASTEXITCODE}
if($acao -eq 'comparar'){
 $indice=[array]::IndexOf($opcoes,'--saida')
 $dest=if($indice -ge 0){$opcoes[$indice+1]}else{Join-Path $cache 'amostras'}
 $alvo=$opcoes[0].Split(':')
 $id='{0}-{1:D4}' -f $alvo[0],[int]$alvo[1]
 & (Join-Path $PSScriptRoot 'painel.ps1') $dest $id
}
exit 0