# 51 单片机工程一键创建（配合 VS Code Keil Assistant 使用）
#
# 用法：
#   .\新建工程.ps1 -Name 14              新建 KEILPROJECT\14
#   .\新建工程.ps1 -Name 14 -Build       新建并立刻编译出 hex
#   .\新建工程.ps1 -Name 14 -Refresh     重建已存在工程的源文件列表（新增/删除 .c 后跑一次）
#   .\新建工程.ps1 -Name 14 -Refresh -Build
#
# 说明：模板位于 KEILPROJECT\_template，芯片固定 AT89C52（要换芯片请在 Keil 里改一次，
# 或用 -Device 指定 Keil 设备名，仅改 Device/RegisterFile 字段）。

param(
    [Parameter(Mandatory = $true)][string]$Name,
    [switch]$Build,
    [switch]$Refresh,
    [string]$Device = "AT89C52",
    [string]$Vendor = "Microchip",
    [string]$Uv4 = "C:\Keil_v5\UV4\UV4.exe"
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
$Tpl  = Join-Path $Root "_template"
$Dst  = Join-Path $Root $Name
$Utf8NoBom = New-Object System.Text.UTF8Encoding($false)

function Get-FileEntries([string]$dir) {
    $sb = New-Object System.Text.StringBuilder
    $map = @{ ".c" = 1; ".h" = 5; ".a51" = 2; ".s" = 2; ".lib" = 4 }
    foreach ($f in Get-ChildItem $dir -File | Where-Object { $map.ContainsKey($_.Extension.ToLower()) } | Sort-Object Name) {
        $type = $map[$f.Extension.ToLower()]
        [void]$sb.Append("            <File>`r`n")
        [void]$sb.Append("              <FileName>$($f.Name)</FileName>`r`n")
        [void]$sb.Append("              <FileType>$type</FileType>`r`n")
        [void]$sb.Append("              <FilePath>.\$($f.Name)</FilePath>`r`n")
        [void]$sb.Append("            </File>`r`n")
    }
    return $sb.ToString()
}

function Write-CppProperties([string]$dir) {
    $json = [IO.File]::ReadAllText((Join-Path $Tpl "template_cpp.json"))
    $escaped = $dir.Replace("\", "\\")
    $json = $json.Replace("__PROJECT_DIR__", $escaped)
    $vc = Join-Path $dir ".vscode"
    if (-not (Test-Path $vc)) { New-Item -ItemType Directory $vc | Out-Null }
    [IO.File]::WriteAllText((Join-Path $vc "c_cpp_properties.json"), $json, $Utf8NoBom)
}

if ($Refresh) {
    if (-not (Test-Path $Dst)) { throw "工程目录不存在：$Dst" }
} else {
    if (Test-Path $Dst) { throw "目录已存在，换个名字或加 -Refresh：$Dst" }
    New-Item -ItemType Directory $Dst | Out-Null
    Copy-Item (Join-Path $Tpl "main.c") (Join-Path $Dst "main.c")
    Write-Host "已创建目录：$Dst"
}

$uvproj = Join-Path $Dst "$Name.uvproj"
$xml = [IO.File]::ReadAllText((Join-Path $Tpl "template.uvproj"))
$xml = $xml.Replace("<OutputName>template</OutputName>", "<OutputName>$Name</OutputName>")
$xml = $xml.Replace("<Device>AT89C52</Device>", "<Device>$Device</Device>")
$xml = $xml.Replace("<Vendor>Microchip</Vendor>", "<Vendor>$Vendor</Vendor>")
if ($Device -ne "AT89C52") {
    Write-Warning "已替换 Device=$Device，但 Cpu 存储器尺寸和 RegisterFile 仍是 AT89C52 的值；首次请在 Keil 里确认一次芯片型号。"
}
$entries = Get-FileEntries $Dst
$xml = [regex]::Replace($xml, '(?s)<Files>.*?</Files>', "<Files>`r`n$entries          </Files>")
[IO.File]::WriteAllText($uvproj, $xml, $Utf8NoBom)
Write-CppProperties $Dst
Write-Host "已生成：$uvproj"
Write-Host "已生成：$Dst\.vscode\c_cpp_properties.json（IntelliSense 头文件路径已填好）"

if ($Build) {
    if (-not (Test-Path $Uv4)) { throw "找不到 UV4.exe：$Uv4" }
    $log = Join-Path $Dst "build.log"
    $p = Start-Process -FilePath $Uv4 -ArgumentList @("-b", "`"$uvproj`"", "-j0", "-o", "`"$log`"") -Wait -PassThru
    $text = if (Test-Path $log) { [IO.File]::ReadAllText($log, [Text.Encoding]::GetEncoding(936)) } else { "(无日志)" }
    Write-Host $text
    $hex = Join-Path $Dst "Objects\$Name.hex"
    if (Test-Path $hex) {
        Write-Host ("编译成功，HEX 已生成：{0}（{1} 字节）" -f $hex, (Get-Item $hex).Length) -ForegroundColor Green
    } else {
        Write-Warning "没生成 hex，UV4 退出码 $($p.ExitCode)，请看上面的日志。"
    }
}

Write-Host ""
Write-Host "接下来在 VS Code 里：文件 → 打开文件夹 → 选 $Dst"
Write-Host "然后在左侧 Keil Assistant 面板点『Open keil uVision project』选 $Name.uvproj，F7 编译。"