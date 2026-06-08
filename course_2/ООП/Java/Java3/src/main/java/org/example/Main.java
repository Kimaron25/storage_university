package org.example;

import Classes.PointsApp;
import javax.swing.*;

public class Main {
    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> {
            new PointsApp().setVisible(true);
        });
    }
}