package org.example;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;

public class IntegerMatrix {
    public static int[][] ReadMatrixFromFile(String Stream) throws IOException {
        try(DataInputStream dis = new DataInputStream(Stream)){
            int cols= dis.readInt();
            int rows= dis.readInt();
            int [][] matrix = new int[rows][cols];
        }

    }
}
