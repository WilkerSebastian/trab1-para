#!/bin/lua

math.randomseed(os.time())

function ExecuteTest(target, type, core)

	local handle = io.popen(
	target == "seq" and
	"./bin/" .. target .. " < test/" .. type .. ".in.txt" or
	"mpirun -np " .. core .. " ./bin/" .. target .. " < test/" .. type .. ".in.txt"
	)

	if handle ~= nil then

		local result = handle:read("*a")

		handle:close()

		local log = io.open("performace.txt", "r")

		local file = io.open("test/" .. type .. ".out.txt", "r")

		if file ~= nil then

			local expected = file:read("*a")

			file:close()

			if log ~= nil then
				
				local time = log:read("*a")

				log:close()

				if result == expected then
					print(string.format("✅ Teste " .. type .. " linhas passou [%ss]", time))
				else
					print(string.format("❌ Teste " .. type .. " linhas falhou!"))
					print(result)
				end

			else

				print("não deu pra analisar a performace")

			end

		end

	end

end

if arg[1] == "seq" then

	os.execute("gcc src/seq.c -o bin/seq")

	if arg[2] == "--run" then
		os.execute("./bin/seq < test/base.in.txt")
	end

elseif arg[1] == "par" then

	os.execute("mpicc src/SortPar.c -o bin/par")

	if arg[2] == "--run" then
		os.execute("mpirun -np " .. arg[3] .. " ./bin/par < test/base.in.txt")
	end

elseif arg[1] == "test" then

	ExecuteTest(arg[2], "base", arg[3])

	ExecuteTest(arg[2], "8", arg[3])

	ExecuteTest(arg[2], "16", arg[3])

	ExecuteTest(arg[2], "32", arg[3])

	ExecuteTest(arg[2], "64", arg[3])

	ExecuteTest(arg[2], "128", arg[3])

	ExecuteTest(arg[2], "1024", arg[3])

	ExecuteTest(arg[2], "131072", arg[3])

	ExecuteTest(arg[2], "1000000", arg[3])

	ExecuteTest(arg[2], "10000000", arg[3])

elseif arg[1] == "random" then

	local file = io.open(arg[3], "w")

	if file == nil then
		print("arquivo de escrite não pode ser criado no caminho " .. arg[3])
		os.exit(1)
	end

	local dna = {'A', 'C', 'G', 'T'}

	for i = 1, tonumber(arg[2]), 1 do
		
		local d = ""

		for _ = 1, math.random(100), 1 do
			d = d .. dna[math.random(4)]		
		end

		if i ~= tonumber(arg[2])  then
			file:write(d .. '\n')
		end 

	end

	file:close()

else
	print(
		"make seq           			// compilar o código sequencial\n" ..
		"make seq --run     			// compilar e executa o código sequencial\n" ..
		"make par           			// compilar o código paralelo\n" ..
		"make par --run <N> 			// compilar e executa o código paralelo com N sendo número de núcleos\n" ..
		"make test seq      			// executar os testes do código sequencial\n" ..
		"make test par <N>  			// executar os teste do código paralelo com N sendo número de núcleos\n" ..
		"make random <lines> <path> 		// gerar arquivos com dnas aleatorios, lines é quantidade de " 	
	)
end

