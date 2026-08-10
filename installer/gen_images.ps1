Add-Type -AssemblyName System.Drawing

function New-GradientBmp {
    param([int]$W, [int]$H, [string]$Out, [switch]$Small)

    $bmp = New-Object System.Drawing.Bitmap($W, $H)
    $g   = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode     = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAlias

    # Background gradient  dark navy → deep violet
    $rect = New-Object System.Drawing.Rectangle(0, 0, $W, $H)
    $top  = [System.Drawing.Color]::FromArgb(8, 14, 44)
    $bot  = [System.Drawing.Color]::FromArgb(72, 18, 120)
    $grad = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
                $rect, $top, $bot,
                [System.Drawing.Drawing2D.LinearGradientMode]::Vertical)
    $g.FillRectangle($grad, $rect)
    $grad.Dispose()

    # Accent stripe on left edge
    $accBrush = New-Object System.Drawing.SolidBrush(
                    [System.Drawing.Color]::FromArgb(140, 160, 80, 255))
    $g.FillRectangle($accBrush, 0, 0, 3, $H)
    $accBrush.Dispose()

    # Decorative rings (glassmorphism)
    $ringPen = New-Object System.Drawing.Pen(
                   [System.Drawing.Color]::FromArgb(22, 255, 255, 255), 1.0)
    foreach ($r in @(90, 68, 48, 32)) {
        $cx = $W + 10; $cy = $H - 30
        $g.DrawEllipse($ringPen, ($cx - $r), ($cy - $r), ($r * 2), ($r * 2))
    }
    $ringPen.Dispose()

    if (-not $Small) {
        # App name
        $tf = New-Object System.Drawing.Font("Segoe UI", 20, [System.Drawing.FontStyle]::Bold)
        $wb = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::White)
        $g.DrawString("Scrapper", $tf, $wb, 12, 22)
        $tf.Dispose()

        # Version pill
        $pill = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb(65, 255, 255, 255))
        $g.FillRectangle($pill, 13, 62, 40, 14)
        $pill.Dispose()
        $vf = New-Object System.Drawing.Font("Segoe UI", 7, [System.Drawing.FontStyle]::Bold)
        $g.DrawString("v 2.0", $vf, $wb, 15, 63)
        $vf.Dispose()

        # Separator line
        $sp = New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb(55, 255, 255, 255), 1)
        $g.DrawLine($sp, 12, 86, ($W - 12), 86)
        $sp.Dispose()

        # Feature list
        $ff   = New-Object System.Drawing.Font("Segoe UI", 7.5)
        $fb   = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb(185, 215, 195, 255))
        $y    = 96
        foreach ($line in @(
            "  Clutch.co profile scraper",
            "  Universal URL scraper",
            "  Email extractor",
            "  CSV & Excel (XLSX) input",
            "  Visual column selection",
            "  Multi-threaded engine"
        )) {
            $g.DrawString($line, $ff, $fb, 10, $y); $y += 17
        }
        $ff.Dispose(); $fb.Dispose()

        # Publisher footer
        $pf = New-Object System.Drawing.Font("Segoe UI", 6.5)
        $pb = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb(100, 220, 200, 255))
        $g.DrawString("ConsultancyOutfit  © 2026", $pf, $pb, 10, ($H - 18))
        $pf.Dispose(); $pb.Dispose()
        $wb.Dispose()
    } else {
        # Small image: just white "S" in a circle
        $cp = New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb(110, 255, 255, 255), 1.5)
        $g.DrawEllipse($cp, 8, 8, 38, 38)
        $cp.Dispose()
        $sf = New-Object System.Drawing.Font("Segoe UI", 22, [System.Drawing.FontStyle]::Bold)
        $sb = New-Object System.Drawing.SolidBrush([System.Drawing.Color]::White)
        $g.DrawString("S", $sf, $sb, 14, 11)
        $sf.Dispose(); $sb.Dispose()
    }

    $g.Dispose()
    $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Bmp)
    $bmp.Dispose()
    Write-Host "  Created: $(Split-Path $Out -Leaf)  ($W x $H)" -ForegroundColor Gray
}

Write-Host "Generating wizard images..." -ForegroundColor DarkCyan
New-GradientBmp -W 164 -H 314 -Out "$PSScriptRoot\wizard_image.bmp"
New-GradientBmp -W 55  -H 55  -Out "$PSScriptRoot\wizard_small.bmp" -Small
Write-Host "  Done." -ForegroundColor Green
