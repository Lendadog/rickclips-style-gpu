param([string]$Pasta,[string]$Id)
$ErrorActionPreference='Stop'
$dir=(Resolve-Path -LiteralPath $Pasta).Path
$tempos=Import-Csv -LiteralPath (Join-Path $dir "$Id-tempos.csv")
$px=Import-Csv -LiteralPath (Join-Path $dir "$Id-pixels.csv")
function Get-RenderMedian([string]$tipo){
 $valores=@($tempos | Where-Object modo -eq $tipo | ForEach-Object {[double]$_.segundos} | Sort-Object)
 $metade=[int][Math]::Floor($valores.Count/2)
 if($valores.Count % 2){return $valores[$metade]}
 return ($valores[$metade-1]+$valores[$metade])/2
}
$c=Get-RenderMedian 'CPU'
$g=Get-RenderMedian 'GPU'
$a=$tempos|Where-Object modo -eq 'GPU' | Select-Object -First 1
$pt=[Globalization.CultureInfo]::GetCultureInfo("pt-BR")
$pagina=[IO.File]::ReadAllText((Join-Path $PSScriptRoot 'painel.html'))
$placa='NVIDIA'
if(Get-Command nvidia-smi.exe -ErrorAction SilentlyContinue){
 $nomePlaca=nvidia-smi.exe --query-gpu=name --format=csv,noheader | Sort-Object {$_ -notlike '*5060*'} |Select-Object -First 1
 if($nomePlaca){$placa=$nomePlaca}
}
$campos=@{
 'id'=[Net.WebUtility]::HtmlEncode($Id)
 'cpu'=$c.ToString('F2',$pt)
 'gpu'=$g.ToString('F2',$pt)
 'gpuName'=[Net.WebUtility]::HtmlEncode($placa)
 'cores'=$a.threads
 'init'=([double]$a.inicializacao_s).ToString('F2',$pt)
 'prep'=([double]$a.preparo_s).ToString('F2',$pt)
 'raios'=([long]$a.raios_gpu).ToString('N0',$pt)
 'vezes'=($tempos.Count/2)
 'ganho'=($c/$g).ToString('F2',$pt)
 'variacao'=([Math]::Abs(100*(1-$g/$c))).ToString('F1',$pt)
 'direcao'=$(if($g -lt $c){'menos'}else{'mais'})
 'pico'=$px.maximo
 'pares'=(100*(1-[double]$px.diferentes/[double]$px.pixels)).ToString('F4',$pt)
 'base'=$a.base
 'extra'=$a.borda
}
foreach($tipo in 'CPU','GPU'){
 $campos['src'+$tipo]=[Convert]::ToBase64String([IO.File]::ReadAllBytes((Join-Path $dir "$Id-$tipo.png")))
}
foreach($k in $campos.Keys){$pagina=$pagina.Replace("{{$k}}",[string]$campos[$k])}
$saida=Join-Path $dir "$Id-comparacao.html"
[IO.File]::WriteAllText($saida,$pagina,[Text.UTF8Encoding]::new($false))
Write-Output "Comparacao: $saida"