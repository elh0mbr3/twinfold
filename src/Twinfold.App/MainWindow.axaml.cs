using System;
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
        ResultText.Text = "The Button was clicked!";
    }
}