.PHONY: pdf clean

pdf:
	latexmk document.tex
	cp build/document.pdf FeeRTOS-Technical-Reference.pdf

clean:
	latexmk -C document.tex
