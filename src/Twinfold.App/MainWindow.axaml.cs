using System;
using System.Runtime.InteropServices;
using Avalonia.Controls;
using Avalonia.Interactivity;

namespace Twinfold.App;

public partial class MainWindow : Window
{
    public MainWindow()
    {
        InitializeComponent();
    }

    private void OnShowVersionClick(object? sender, RoutedEventArgs e)
    {
        IntPtr pointer = NativeMethods.tf_version();
        string? version = Marshal.PtrToStringUTF8(pointer);
        ResultText.Text = $"Twinfold core version: {version}";
    }
}