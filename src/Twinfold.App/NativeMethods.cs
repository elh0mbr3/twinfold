using System;
using System.Runtime.InteropServices;

namespace Twinfold.App;

internal static class NativeMethods
{
    private const string Library = "twinfold";

    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr tf_version();
}