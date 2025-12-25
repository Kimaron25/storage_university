package org.example;

import java.io.*;
import java.nio.file.Path;
import java.util.Scanner;

import static java.lang.System.in;

public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(in);
        System.out.println("Enter filepath:");
        String path = scanner.nextLine();
        File file = Path.of(path).toFile();

        if(file.exists()) {
            try(FileInputStream in = new FileInputStream(file)) {
                int[][] data = readData(in);
                int[] result = calculate(data);

                for(int i : result) {
                    System.out.println(i);
                }
                System.out.println();
            }
            catch(IOException e) {
                System.out.println("Error: " + e.getMessage());
            }
        }

    }

    public static int[][] readData(InputStream in) throws IOException {
        // rows, columns, 0, 1, 2,...
        DataInputStream dis = new DataInputStream(in);
        int rows = dis.readInt();
        int columns = dis.readInt();

        int[][] data = new int[rows][columns];

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                data[i][j] = dis.readInt();
            }
        }

        return data;
    }

    public static int[] calculate(int[][] data) {
        int[] result = new int[data.length];
        for (int i = 0; i < data.length; i++) {
            int sum = 0;
            for (int j = 0; j < data[i].length; j++) {
                sum += data[i][j];
            }
            result[i] = sum;
        }

        return result;
    }
}

